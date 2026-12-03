#include "SRATS.h"

SRATS::SRATS()
{

}

SRATS::SRATS(Requirement req)
{
    rid = req.get_rid();
    body = req.get_body();
    comments = req.get_comments();
    type = req.get_type();
    level = LEVEL_SRATS;
    safety = req.get_safety();
    derived = req.get_derived();
}

std::list<std::string>* SRATS::get_linked_hlrs()
{
    return &linked_hlrs;
}
