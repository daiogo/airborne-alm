#include "LLR.h"

LLR::LLR()
{

}

LLR::LLR(Requirement req)
{
    rid = req.get_rid();
    body = req.get_body();
    comments = req.get_comments();
    type = req.get_type();
    level = LEVEL_LLR;
    safety = req.get_safety();
    derived = req.get_derived();
}

std::list<std::string>* LLR::get_linked_hlrs()
{
    return &linked_hlrs;
}
