#pragma once

#include "DAO.h"
#include "nlohmann/json.hpp"
#include <string>
#include <fstream>

class App;

using nlohmann::json;

class JSONdb : public DAO {
private:

public:
    JSONdb();
    void init();
    bool save(App* app_ptr);
    bool load(App* app_ptr);
    template <typename T>
    static json save_document(Document* doc_ptr);
    template <typename T>
    static void load_document(Document* doc_ptr, json json_doc);
};


