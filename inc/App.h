#pragma once

#include "AirborneSystem.h"
#include "DAO.h"
#include <vector>
#include <memory>

typedef enum {
    SYS = 1,
    DOC = 2,
    REQ = 3,
    EXIT = 4,
} UIState;

class DAO;

class App {
private:
    std::vector<AirborneSystem> system_list;
    AirborneSystem *selected_context;
    Document *selected_document;
    UIState ui_state;
    std::unique_ptr<DAO> dao_obj;

public:
    App();
    void run();
    UIState select_system();
    UIState select_document();
    UIState select_action();
    void create_requirement();
    void read_requirement();
    void update_requirement();
    void delete_requirement();
    void link_requirements();
    void edit_document();
    void export_document();
    void create_system();
    void present_req_edit_options(Requirement *req_ptr);
    void print_requirement(Requirement *req_ptr);
    std::vector<AirborneSystem>* get_system_list();
};
