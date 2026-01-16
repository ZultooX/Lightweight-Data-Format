#pragma once

#include <string>
#include <unordered_map>

namespace ldf 
{
	template<typename T>
	struct DocumentEntry
	{
		std::string name;
		T value;
	};
}