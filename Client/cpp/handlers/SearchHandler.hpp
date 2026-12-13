#pragma once

#include "../models/SearchModel.hpp"
#include "IHandler.hpp"

class SearchHandler : public IHandler
{
public:
    explicit SearchHandler(SearchModel *searchModel);
    void handle(const QByteArray &payload) override;

private:
    SearchModel *_searchModel;
};
