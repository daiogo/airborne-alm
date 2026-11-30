#pragma once

#include "DAO.h"
#include "Document.h"
#include <string>
#include <vector>

class XMLdb : public DAO {
private:
    static std::string escape_xml(const std::string& value);
    static std::string unescape_xml(const std::string& value);
    static std::string get_tag_value(const std::string& xml, const std::string& tag);
    static std::string get_tag_content(const std::string& xml, const std::string& tag);
    static std::vector<std::string> get_tag_blocks(const std::string& xml, const std::string& tag);

public:
    XMLdb();
    void init();
    bool save(App* app_ptr);
    bool load(App* app_ptr);

    template <typename T>
    static std::string save_document(Document* doc_ptr);

    template <typename T>
    static void load_document(Document* doc_ptr, const std::string& xml_doc);
};
