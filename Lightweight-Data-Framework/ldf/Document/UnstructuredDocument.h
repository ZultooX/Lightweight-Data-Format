#pragma once

#include "../Parser/TypeParser.hpp"
#include "../Schema/DataSchema.h"
#include "../Document/DocumentEntry.h"

#include <string>

#define LDF_DOCUMENT_STREAM_OPERATOR(_TYPE)										\
	inline ldf::Document& operator<<(ldf::Document& doc, const _TYPE& data)		\
	{																			\
		doc.AddLine(data);														\
		return doc;																\
	}

namespace ldf
{
	class Document
	{
	public:
		template<typename T>
		inline void AddLine(const T& data)
		{
			BeginEntry();
			if constexpr (requires (const T & v) {
				{ DataSchema<T>::Serialize(v) } -> std::convertible_to<std::string>;
			})
			{
				buffer += static_cast<std::string>(DataSchema<T>::Serialize(data));
			}
			else
			{
				buffer += TypeParser<T>::Serialize(data);
			}
			EndEntry();
		}

		template<typename T>
		inline void AddLine(const DocumentEntry<T>& data)
		{
			BeginEntry();
			buffer += data.name;
			buffer += "=";
			buffer += TypeParser<T>::Serialize(data.value);
			EndEntry();
		}

		inline void AddLine(const std::string& data)
		{
			BeginEntry();
			buffer += data;
			EndEntry();
		}

		inline void AddLine(const char* data)
		{
			BeginEntry();
			buffer += std::string(data);
			EndEntry();
		}

		inline void BeginEntry() { buffer += "["; }
		inline void EndEntry() { buffer += "]"; }


		void NextEntry()
		{
			buffer += '\n';
		}

	public:
		void Deserialize();









	private:
		std::string buffer = "";
	};

	template<typename T>
	inline ldf::Document& operator<<(ldf::Document& doc, const T& data)
	{
		doc.AddLine(data);
		return doc;
	}
}