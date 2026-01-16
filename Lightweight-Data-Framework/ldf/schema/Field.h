#pragma once

namespace ldf 
{
	struct Field 
	{
		const char* name;
		size_t offset;
		std::string(*serialize)(const void*);
	};
}