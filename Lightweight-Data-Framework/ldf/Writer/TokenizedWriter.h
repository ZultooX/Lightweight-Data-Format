#pragma once

#include <string_view>
#include <string>

#include "../schema/DataSchema.h"
#include "../schema/Field.h"

namespace ldf
{
	class TokenWriter
	{
	public:
		static constexpr bool tokenized = true;

		static void BeginObject(const char* name);
		static void EndObject();

		static void BeginFields();
		static void EndFields();

		template<typename T>
		static void WriteSchema(const T& data);

	private:
		static inline std::string buffer;
	};

	template<typename T>
	inline void TokenWriter::WriteSchema(const T& data)
	{
		BeginObject(DataSchema<T>::name);
		BeginFields();

		for (const Field& field : DataSchema<T>::fields)
		{
			buffer += field.name;
			buffer += "=";
			buffer += field.serialize(&data);
		}

		EndFields();
		EndObject();
	}

}