#pragma once

#include <string_view>

namespace ldf
{
    class Reader
    {
    public:
        explicit Reader(std::string_view doc);

        // Object-level iteration
        bool NextObject();                 // move to next object
        std::string_view ObjectType() const;

        // Field-level reads (relative to current object)
        template<typename T>
        T ReadField();

        void SkipObject();

    private:
        const char* ptr;       // current cursor
        const char* end;       // end of buffer

        // object boundaries
        const char* obj_begin;
        const char* obj_end;
    };

    template<typename T>
    inline T Reader::ReadField()
    {
        return T();
    }

}