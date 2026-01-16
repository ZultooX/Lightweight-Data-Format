#pragma once

#include "TypeParser.h"

#include <string>
#include <charconv>

namespace ldf {
	template<>
	struct TypeParser<int>
	{
		static inline std::string Serialize(const int& data)
		{
			return std::to_string(data);
		}

		static inline void Deserialize(void* dataPtr, std::string& value)
		{
			int* data = reinterpret_cast<int*>(reinterpret_cast<char*>(dataPtr));

			int result = 0;
			auto [ptr, ec] = std::from_chars(value.data(), value.data() + value.size(), result);

			*data = result;
		}
	};

	template<>
	struct TypeParser<float>
	{
		static inline std::string Serialize(const float& data)
		{
			return std::to_string(data);
		}

		static inline void Deserialize(void* dataPtr, std::string& value)
		{
			float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(dataPtr));

			float result = 0;
			auto [ptr, ec] = std::from_chars(value.data(), value.data() + value.size(), result);

			*data = result ;
		}
	};



	template<>
	struct TypeParser<std::string>
	{
		static inline const std::string& Serialize(const std::string& data)
		{
			return data;
		}

		static inline void Deserialize(void* dataPtr, std::string& value)
		{
			std::string* data = reinterpret_cast<std::string*>(dataPtr);

			*data = value;
		}
	};
}