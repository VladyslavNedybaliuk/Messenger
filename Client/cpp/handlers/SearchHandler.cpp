#include "SearchHandler.hpp"
#include "MessageTypes.hpp"

SearchHandler::SearchHandler(SearchModel *searchModel)
    : _searchModel(searchModel)

{}

void SearchHandler::handle(const QByteArray &payload)
{
    QDataStream in(payload);
    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);
    switch (action) {
    case Action::Success: {
        QList<SearchItem> items;
        in >> items;
        _searchModel->setResults(items);

        break;
    }

    default:
        break;
    }
}
