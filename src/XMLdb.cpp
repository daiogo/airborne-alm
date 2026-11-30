#include "AirborneSystem.h"
#include "XMLdb.h"
#include <fstream>
#include <sstream>
#include <type_traits>

XMLdb::XMLdb()
{

}

void XMLdb::init()
{
    filepath = "./db/airborne-alm-data.xml";
}

std::string XMLdb::escape_xml(const std::string& value)
{
    std::string result;
    result.reserve(value.size());

    for (char c : value)
    {
        switch (c)
        {
        case '&':
            result += "&amp;";
            break;
        case '<':
            result += "&lt;";
            break;
        case '>':
            result += "&gt;";
            break;
        case '"':
            result += "&quot;";
            break;
        case '\'':
            result += "&apos;";
            break;
        default:
            result += c;
            break;
        }
    }

    return result;
}

std::string XMLdb::unescape_xml(const std::string& value)
{
    std::string result = value;

    const std::pair<std::string, std::string> entities[] = {
        {"&amp;", "&"},
        {"&lt;", "<"},
        {"&gt;", ">"},
        {"&quot;", "\""},
        {"&apos;", "'"}
    };

    for (const auto& entity : entities)
    {
        std::size_t pos = 0;
        while ((pos = result.find(entity.first, pos)) != std::string::npos)
        {
            result.replace(pos, entity.first.length(), entity.second);
            pos += entity.second.length();
        }
    }

    return result;
}

std::string XMLdb::get_tag_content(const std::string& xml, const std::string& tag)
{
    const std::string open_tag = "<" + tag + ">";
    const std::string close_tag = "</" + tag + ">";

    std::size_t start = xml.find(open_tag);
    if (start == std::string::npos)
    {
        return "";
    }

    start += open_tag.length();
    std::size_t end = xml.find(close_tag, start);

    if (end == std::string::npos)
    {
        return "";
    }

    return xml.substr(start, end - start);
}

std::string XMLdb::get_tag_value(const std::string& xml, const std::string& tag)
{
    return unescape_xml(get_tag_content(xml, tag));
}

std::vector<std::string> XMLdb::get_tag_blocks(const std::string& xml, const std::string& tag)
{
    std::vector<std::string> blocks;
    const std::string open_tag = "<" + tag + ">";
    const std::string close_tag = "</" + tag + ">";

    std::size_t search_pos = 0;

    while (true)
    {
        std::size_t start = xml.find(open_tag, search_pos);
        if (start == std::string::npos)
        {
            break;
        }

        start += open_tag.length();

        std::size_t end = xml.find(close_tag, start);
        if (end == std::string::npos)
        {
            break;
        }

        blocks.push_back(xml.substr(start, end - start));
        search_pos = end + close_tag.length();
    }

    return blocks;
}

bool XMLdb::save(App* app_ptr)
{
    file.open(filepath, std::ios::out | std::ios::trunc);

    if (!file.is_open())
    {
        return false;
    }

    file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    file << "<airborne_systems>\n";

    for (auto& system : *(app_ptr->get_system_list()))
    {
        file << "  <system>\n";
        file << "    <name>" << escape_xml(system.get_name()) << "</name>\n";
        file << "    <id_prefix>" << escape_xml(system.get_id_prefix()) << "</id_prefix>\n";
        file << "    <id_count>" << system.get_id_count() << "</id_count>\n";
        file << "    <dal>" << escape_xml(system.get_dal()) << "</dal>\n";
        file << "    <crs_doc>\n" << save_document<SRATS>(system.get_crs()) << "    </crs_doc>\n";
        file << "    <srd_doc>\n" << save_document<HLR>(system.get_srd()) << "    </srd_doc>\n";
        file << "    <sdd_doc>\n" << save_document<LLR>(system.get_sdd()) << "    </sdd_doc>\n";
        file << "  </system>\n";
    }

    file << "</airborne_systems>\n";
    file.close();

    return true;
}

template <typename T>
std::string XMLdb::save_document(Document* doc_ptr)
{
    std::ostringstream xml;

    if constexpr (std::is_same_v<T, SRATS>)
    {
        xml << "      <system_overview>" << escape_xml(doc_ptr->get_system_overview())
            << "</system_overview>\n";
    }
    else if constexpr (std::is_same_v<T, HLR>)
    {
        xml << "      <software_overview>" << escape_xml(doc_ptr->get_software_overview())
            << "</software_overview>\n";
    }
    else if constexpr (std::is_same_v<T, LLR>)
    {
        xml << "      <design_overview>" << escape_xml(doc_ptr->get_design_overview())
            << "</design_overview>\n";
    }

    xml << "      <title>" << escape_xml(doc_ptr->get_title()) << "</title>\n";
    xml << "      <purpose>" << escape_xml(doc_ptr->get_purpose()) << "</purpose>\n";
    xml << "      <scope>" << escape_xml(doc_ptr->get_scope()) << "</scope>\n";
    xml << "      <referenced_docs>" << escape_xml(doc_ptr->get_referenced_docs()) << "</referenced_docs>\n";
    xml << "      <acronyms>" << escape_xml(doc_ptr->get_acronyms()) << "</acronyms>\n";
    xml << "      <appendix>" << escape_xml(doc_ptr->get_appendix()) << "</appendix>\n";
    xml << "      <requirements>\n";

    for (auto& requirement : *((std::list<T>*)doc_ptr->get_requirements_list_ptr()))
    {
        xml << "        <requirement>\n";
        xml << "          <rid>" << escape_xml(requirement.get_rid()) << "</rid>\n";
        xml << "          <body>" << escape_xml(requirement.get_body()) << "</body>\n";
        xml << "          <comments>" << escape_xml(requirement.get_comments()) << "</comments>\n";
        xml << "          <type>" << static_cast<int>(requirement.get_type()) << "</type>\n";
        xml << "          <level>" << static_cast<int>(requirement.get_level()) << "</level>\n";
        xml << "          <safety>" << (requirement.get_safety() ? 1 : 0) << "</safety>\n";
        xml << "          <derived>" << (requirement.get_derived() ? 1 : 0) << "</derived>\n";

        if constexpr (std::is_same_v<T, SRATS> || std::is_same_v<T, LLR>)
        {
            xml << "          <linked_hlrs>\n";
            for (auto& id : *(requirement.get_linked_hlrs()))
            {
                xml << "            <id>" << escape_xml(id) << "</id>\n";
            }
            xml << "          </linked_hlrs>\n";
        }
        else if constexpr (std::is_same_v<T, HLR>)
        {
            xml << "          <linked_srats>\n";
            for (auto& id : *(requirement.get_linked_srats()))
            {
                xml << "            <id>" << escape_xml(id) << "</id>\n";
            }
            xml << "          </linked_srats>\n";

            xml << "          <linked_llrs>\n";
            for (auto& id : *(requirement.get_linked_llrs()))
            {
                xml << "            <id>" << escape_xml(id) << "</id>\n";
            }
            xml << "          </linked_llrs>\n";
        }

        xml << "        </requirement>\n";
    }

    xml << "      </requirements>\n";
    return xml.str();
}

bool XMLdb::load(App* app_ptr)
{
    std::ifstream input(filepath);

    if (!input.is_open())
    {
        return false;
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();
    input.close();

    const std::string xml_file = buffer.str();
    const std::vector<std::string> systems = get_tag_blocks(xml_file, "system");

    AirborneSystem as;

    for (const auto& system_xml : systems)
    {
        as.set_name(get_tag_value(system_xml, "name"));
        as.set_id_prefix(get_tag_value(system_xml, "id_prefix"));
        as.set_id_count(static_cast<unsigned int>(std::stoul(get_tag_value(system_xml, "id_count"))));
        as.set_dal(get_tag_value(system_xml, "dal"));

        load_document<SRATS>(as.get_crs(), get_tag_value(system_xml, "crs_doc"));
        load_document<HLR>(as.get_srd(), get_tag_value(system_xml, "srd_doc"));
        load_document<LLR>(as.get_sdd(), get_tag_value(system_xml, "sdd_doc"));

        app_ptr->get_system_list()->push_back(as);

        as.get_crs()->get_requirements_list_ptr()->clear();
        as.get_srd()->get_requirements_list_ptr()->clear();
        as.get_sdd()->get_requirements_list_ptr()->clear();
    }

    return true;
}

template <typename T>
void XMLdb::load_document(Document* doc_ptr, const std::string& xml_doc)
{
    T req;

    if constexpr (std::is_same_v<T, SRATS>)
    {
        doc_ptr->set_system_overview(get_tag_value(xml_doc, "system_overview"));
    }
    else if constexpr (std::is_same_v<T, HLR>)
    {
        doc_ptr->set_software_overview(get_tag_value(xml_doc, "software_overview"));
    }
    else if constexpr (std::is_same_v<T, LLR>)
    {
        doc_ptr->set_design_overview(get_tag_value(xml_doc, "design_overview"));
    }

    doc_ptr->set_title(get_tag_value(xml_doc, "title"));
    doc_ptr->set_purpose(get_tag_value(xml_doc, "purpose"));
    doc_ptr->set_scope(get_tag_value(xml_doc, "scope"));
    doc_ptr->set_referenced_docs(get_tag_value(xml_doc, "referenced_docs"));
    doc_ptr->set_acronyms(get_tag_value(xml_doc, "acronyms"));
    doc_ptr->set_appendix(get_tag_value(xml_doc, "appendix"));

    const std::string requirements_xml = get_tag_content(xml_doc, "requirements");
    const std::vector<std::string> requirements = get_tag_blocks(requirements_xml, "requirement");

    for (const auto& requirement_xml : requirements)
    {
        req.set_rid(get_tag_value(requirement_xml, "rid"));
        req.set_body(get_tag_value(requirement_xml, "body"));
        req.set_comments(get_tag_value(requirement_xml, "comments"));
        req.set_type(static_cast<ReqType>(std::stoi(get_tag_value(requirement_xml, "type"))));
        req.set_level(static_cast<ReqLevel>(std::stoi(get_tag_value(requirement_xml, "level"))));
        req.set_safety(std::stoi(get_tag_value(requirement_xml, "safety")) != 0);
        req.set_derived(std::stoi(get_tag_value(requirement_xml, "derived")) != 0);

        if constexpr (std::is_same_v<T, SRATS> || std::is_same_v<T, LLR>)
        {
            req.get_linked_hlrs()->clear();
            const std::string linked_xml = get_tag_content(requirement_xml, "linked_hlrs");
            for (const auto& id_xml : get_tag_blocks(linked_xml, "id"))
            {
                req.get_linked_hlrs()->push_back(unescape_xml(id_xml));
            }
        }
        else if constexpr (std::is_same_v<T, HLR>)
        {
            req.get_linked_srats()->clear();
            req.get_linked_llrs()->clear();

            const std::string linked_srats_xml = get_tag_content(requirement_xml, "linked_srats");
            for (const auto& id_xml : get_tag_blocks(linked_srats_xml, "id"))
            {
                req.get_linked_srats()->push_back(unescape_xml(id_xml));
            }

            const std::string linked_llrs_xml = get_tag_content(requirement_xml, "linked_llrs");
            for (const auto& id_xml : get_tag_blocks(linked_llrs_xml, "id"))
            {
                req.get_linked_llrs()->push_back(unescape_xml(id_xml));
            }
        }

        ((std::list<T>*)doc_ptr->get_requirements_list_ptr())->push_back(req);
    }
}
