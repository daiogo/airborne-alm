#pragma once

#include "App.h"
#include <string>
#include <fstream>

class App;

class DAO {
protected:
    std::string filepath;
    std::fstream file;

public:
    virtual void init() = 0;
    virtual bool save(App* app_ptr) = 0;
    virtual bool load(App* app_ptr) = 0;
};

