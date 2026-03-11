#ifndef types_h_INCLUDED
#define types_h_INCLUDED

#include <istream>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T> 
struct Range
{
	T low{}, high{};

	friend std::istream& operator>>(std::istream& is, Range<T>& range)
	{
		char ignore{};
		return is>>range.low>>ignore>>range.high;
	}

	friend std::ostream& operator<<(std::ostream& os, const Range<T>& range)
	{
		return os<<range.low<<' '<<range.high;
	}
};

struct Point
{
	int x{0}, y{0};

	friend std::istream& operator>>(std::istream& is, Point& point)
	{
		char ignore{};
		return is>>point.x>>ignore>>point.y;
	}

	friend std::ostream& operator<<(std::ostream& os, const Point& point)
	{
		return os<<point.x<<' '<<point.y;
	}
};

struct Date
{
	int day{0}, month{0}, year{0};

	friend std::ostream& operator<<(std::ostream& os, const Date& date)
	{
		return os<<date.day<<'/'<<date.month<<'/'<<date.year;
	}
};

#endif // types_h_INCLUDED
