#include "TokenizedWriter.h"


namespace ldf
{
	void TokenWriter::BeginObject(const char* name)
	{
		buffer += std::string("[") + std::string(name);
	}
	void TokenWriter::EndObject()
	{
		buffer += "]";
	}

	void TokenWriter::BeginFields()
	{
		buffer += std::string("{");
	}
	void TokenWriter::EndFields()
	{
		buffer += "}";
	}
}