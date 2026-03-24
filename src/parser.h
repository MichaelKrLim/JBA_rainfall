#ifndef parser_h_INCLUDED
#define parser_h_INCLUDED

#include <sqlite_orm/sqlite_orm.h>

#include "types.h"

#include <filesystem>
#include <fstream>
#include <optional>
#include <print>
#include <sstream>

inline std::optional<std::filesystem::path> parse_args(int argc, const char* argv[])
{
	if(argc!=2)
		return std::nullopt;

	return argv[1];
}

inline void output_usage()
{
	std::println("usage: create_rainfall_table <precipitation file path>");
}

inline void consume_until_equals(std::istream& is)
{
	char c{};
	while(c!='=')
		is>>c;
}

class Header
{
	public:

	std::string source{""}, format{""}, dataset{""};
	Range<double> longitude{}, latitude{};
	Point grid_position{};
	int boxes{0};
	Range<int> years{};
	double multiplier{0.0};
	int missing_sentinel{0};

	Header(std::ifstream& data_file)
	{
		std::getline(data_file,source);
		std::getline(data_file,format);
		std::getline(data_file,dataset);

		consume_until_equals(data_file);
		data_file>>longitude;
		consume_until_equals(data_file);
		data_file>>latitude;
		consume_until_equals(data_file);
		data_file>>grid_position;
		consume_until_equals(data_file);
		data_file>>boxes;
		consume_until_equals(data_file);
		data_file>>years;
		consume_until_equals(data_file);
		data_file>>multiplier;
		consume_until_equals(data_file);
		data_file>>missing_sentinel;
		std::string ignore;
		std::getline(data_file,ignore);
	}

	friend std::ostream& operator<<(std::ostream& out, const Header& header)
	{
		return out<<header.source<<"\n"
			<<header.format<<"\n"
			<<header.dataset<<"\n"
			<<"longitude: "<<header.longitude<<"\n"
			<<"latitude: "<<header.latitude<<"\n"
			<<"grid position: "<<header.grid_position<<"\n"
			<<"boxes: "<<header.boxes<<"\n"
			<<"years: "<<header.years<<"\n"
			<<"multiplier: "<<header.multiplier<<"\n"
			<<"missing value: "<<header.missing_sentinel;
	}
};

struct Record
{
	int x{0}, y{0};
	Date date{};
	std::optional<int> value{std::nullopt};

	std::string stringify_date() const
	{
		return std::format("{}/{}/{}", date.day, date.month, date.year);
	}

	void set_date_from_string(const std::string& string)
	{
		std::istringstream iss{string};
		iss>>date.day;
		iss.ignore();
		iss>>date.month;
		iss.ignore();
		iss>>date.year;
	}
};

inline void read_data(auto& storage, std::ifstream& data_file, const Range<int>& date, const int num_boxes, const int missing_sentinel)
{
	storage.begin_transaction();

	for(int current_box{0}; current_box<num_boxes && data_file.peek()!=EOF; ++current_box)
	{
		consume_until_equals(data_file);
		int x,y;
		data_file>>x;
		data_file.ignore();
		data_file>>y>>std::ws;
		for(int current_year{date.low}; current_year<=date.high && data_file.peek()!=EOF; ++current_year)
		{
			std::string line{};
			std::getline(data_file,line);
			std::istringstream iss{line};
			int value;
			int month{1};
			std::vector<Record> records_to_commit;
			for(; iss>>value; ++month)
			{
				Date current_date{1,month,current_year};
				Record new_record{.x=x, .y=y, .date=current_date, .value=(value==missing_sentinel)? std::nullopt : std::optional{value}};
				records_to_commit.push_back(new_record);
			}
			if(month!=13)
				std::println("invalid/incomplete line skipped: {}",line);
			else
			{
				for(const auto& record : records_to_commit)
					storage.insert(record);
			}
		}
	}

	storage.commit();
}

inline auto create_table(const std::string& database_name)
{
	using namespace sqlite_orm;
	auto db = make_storage(database_name,
		make_table("data",
			make_column("Xref", &Record::x),
			make_column("Yref", &Record::y),
			make_column("Date", &Record::set_date_from_string, &Record::stringify_date),
			make_column("Value", &Record::value)
		)
	);
	db.sync_schema();
	return db;
}

#endif // parser_h_INCLUDED
