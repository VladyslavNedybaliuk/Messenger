#include "AvatarEncoder.hpp"

#include <QBuffer>
#include <QFile>
#include <QImage>
#include <QImageReader>

namespace AvatarEncoder {

QByteArray encode(const QUrl &fileUrl, QString *error)
{
    auto fail = [error](const QString &message) {
        if (error)
            *error = message;
        return QByteArray();
    };

    const QString path = fileUrl.isLocalFile() ? fileUrl.toLocalFile() : fileUrl.toString();

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return fail(QStringLiteral("Cannot open photo: %1").arg(file.errorString()));

    QImageReader reader(&file);
    reader.setAutoTransform(true);
    const QImage image = reader.read();
    if (image.isNull())
        return fail(QStringLiteral("Cannot read photo: %1").arg(reader.errorString()));

    const int side = qMin(image.width(), image.height());
    const QImage square
        = image.copy((image.width() - side) / 2, (image.height() - side) / 2, side, side)
              .scaled(kSize, kSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QByteArray bytes;
    for (int quality = 85; quality >= 45; quality -= 10) {
        QByteArray candidate;
        QBuffer buffer(&candidate);
        if (!buffer.open(QIODevice::WriteOnly) || !square.save(&buffer, "JPEG", quality))
            return fail(QStringLiteral("Cannot encode photo."));
        bytes = std::move(candidate);
        if (bytes.size() <= kMaxBytes)
            break;
    }

    if (bytes.size() > kMaxBytes)
        return fail(QStringLiteral("Photo is too large to upload."));

    return bytes;
}

}
