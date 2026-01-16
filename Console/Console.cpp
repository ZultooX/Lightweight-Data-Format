#include "ldf/ldf.hpp"

#include <iostream>

struct Human
{
	int age;
	std::string birthmonth;
	float height;
};


SCHEMA(Human, 
	SCHEMA_FIELD(age), 
	SCHEMA_FIELD(birthmonth),
	SCHEMA_FIELD(height))




int main()
{
	Human ragnar = { 15, "August", 1.78f };
	Human per = { 04, "November", 0.32f };
	Human konrad = { 12, "April", 1.62f };

	ldf::StructuredDocument doc;
	doc.AddObject(ragnar);
	doc.AddObject(per);
	doc.AddObject(konrad);


	//doc << ragnar;
	//doc << ldf::DocumentEntry<int>("Resolution", 233);
	//doc << per;
	//doc << konrad;
}