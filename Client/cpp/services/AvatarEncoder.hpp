#pragma once

#include <QByteArray>
#include <QString>
#include <QUrl>

namespace AvatarEncoder {

constexpr int kSize = 512;
constexpr qsizetype kMaxBytes = 512 * 1024;

QByteArray encode(const QUrl &fileUrl, QString *error);

}
