#include <sqlite_orm/sqlite_orm.h>

#include "parser.h"

#include <fstream>
#include <iostream>
#include <print>

int main(int argc, const char* argv[])
{
	const auto data_file_path{parse_args(argc, argv)};

	if(!data_file_path)
	{
		output_usage();
		return EXIT_FAILURE;
	}

	std::ifstream data_file{data_file_path.value()};
	if(!data_file.is_open())
	{
		output_usage();
		return EXIT_FAILURE;
	}

	const Header header{data_file};
	auto storage{create_table("rainfall.sqlite")};
	read_data(storage, data_file, header.years, header.boxes, header.missing_sentinel);
	std::cout<<header<<"\n";
	std::println("\nsuccess!");
}
