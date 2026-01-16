#pragma once

#include "Document/Document.h"
#include "Document/DocumentEntry.h"

#include "Schema/DataSchema.h"
#include "Schema/Field.h"

#define SCHEMA_FIELD(FieldName)																					\
{																												\
	#FieldName, offsetof(CLASS_NAME, FieldName),																\
		[](const void* data) -> std::string																		\
		{																										\
			return ldf::TypeParser<decltype(CLASS_NAME::FieldName)>::Serialize(reinterpret_cast<const CLASS_NAME*>(data)->FieldName);			\
		}																										\
}



#define SCHEMA(ClassName, ...)																	\
template<> struct ldf::DataSchema<ClassName>													\
{																								\
	static constexpr const char* name = #ClassName;												\
																								\
	using CLASS_NAME = ClassName;																\
	template<typename Writer>																	\
	static inline std::string Serialize(Writer& writer, const CLASS_NAME& data)					\
	{																							\
		std::string output = #ClassName;														\
																								\
		for (const Field& field : fields)														\
		{																						\
			output += " ";																		\
			output += field.name;																\
			output += "=";																		\
			output += field.serialize(&data);													\
		}																						\
		return output;																			\
	}																							\
	static inline CLASS_NAME Deserialize(const CLASS_NAME& data)								\
	{																							\
																								\
	}																							\
																								\
	static constexpr ldf::Field fields[] = { __VA_ARGS__ };										\
																								\
	static constexpr int fieldCount = sizeof(fields) / sizeof(ldf::Field);						\
};