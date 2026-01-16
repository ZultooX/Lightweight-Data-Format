#include "Reader.h"

ldf::Reader::Reader(std::string_view doc)
{
}

bool ldf::Reader::NextObject()
{
    
    return false;
}

std::string_view ldf::Reader::ObjectType() const
{
    return std::string_view();
}

void ldf::Reader::SkipObject()
{
}
