#pragma once

#include "../Parser/TypeParser.hpp"
#include "../Schema/DataSchema.h"
#include "../Document/DocumentEntry.h"
#include "../Writer/TokenizedWriter.h"

#include <string>


namespace ldf
{
	class StructuredDocument
	{
	public:
		template<typename T>
		inline void AddObject(const T& data)
		{
			// T could be anything.










			if constexpr (requires (TokenWriter& w, const T & v) {
				{ DataSchema<T>::Serialize(w, v) } -> std::convertible_to<std::string>;
			})
			{
				writer.WriteSchema<T>(data);
			}
			else
			{
				//buffer += TypeParser<T>::Serialize(data);
			}
		}

	private:
		std::string buffer;
		TokenWriter writer;




	/*public:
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
		std::string buffer = "";*/
	};

	template<typename T>
	inline ldf::StructuredDocument& operator<<(ldf::StructuredDocument& doc, const T& data)
	{
		doc.AddObject(data);
		return doc;
	}

	template<typename U>
	inline ldf::StructuredDocument& operator<<(ldf::StructuredDocument& doc, const ldf::DocumentEntry<U>& data)
	{
		doc.AddObject(data);
		return doc;
	}
}