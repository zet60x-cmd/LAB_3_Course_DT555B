#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <limits.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

//Limitations and assumptions: int is used for storing number of days
//between reference date and final date,

typedef enum
{
	SUNDAY,
	MONDAY,
	TUESDAY,
	WEDNESDAY,
	THURSDAY,
	FRIDAY,
	SATURDAY
}week_day;


//------------------------------------Year--------------------------------------------
#define NUM_OF_DAYS_LEAP_YR 366
#define NUM_OF_DAYS_NON_LEAP_YR 365
#define YEAR_MAX (INT_MAX / NUM_OF_DAYS_LEAP_YR)

// Check if year passed as argument is a leap year
bool is_leap_year(int year)
{
	if ((year % 4 == 0) && (year % 100 != 0) || (year % 400 == 0))
		return true;
	return false;
}
//------------------------------------Year--------------------------------------------


//------------------------------------Date--------------------------------------------
//Constants
#define JAN 31
#define FEB_NON_LEAP 28
#define FEB_LEAP 29
#define MAR 31
#define APR 30
#define MAY 31
#define JUN 30
#define JUL 31
#define AUG 31
#define SEP 30
#define OCT 31
#define NOV 30
#define DEC 31
#define DATE_SIZE 3
#define START_YEAR 1
#define START_MONTH 1
const int months[] = { JAN, FEB_NON_LEAP, MAR, APR, MAY,
	JUN, JUL, AUG, SEP, OCT, NOV, DEC };

//Given a date array (format [day, month, year]) calculates number of days between 
//specified date and reference date ([1,1,1]). First day is considered Monday.
//Counting is inclusive.
int calculate_date_distance(int date[DATE_SIZE])
{
	int day_dist = date[0];
	int month_dist = date[1];
	int year_dist = date[2];

	int sum_of_days = 0;

	//Year distance
	for (int year = START_YEAR; year < year_dist; year++)
	{
		
		if (is_leap_year(year))
			sum_of_days += NUM_OF_DAYS_LEAP_YR;
		else
			sum_of_days += NUM_OF_DAYS_NON_LEAP_YR;
	}

	//Month distance
	bool current_is_leap = is_leap_year(year_dist);

	for (int month = START_MONTH; month < month_dist; month++)
	{
		//If February check for leap
		if (month == 2)
			sum_of_days += (current_is_leap ? FEB_LEAP : FEB_NON_LEAP);
		else
			sum_of_days += months[month - 1];
	}

	//Day distance
	
	//If start date is end date
	if ((year_dist == 1) && (month_dist == 1) && (day_dist == 1))
		sum_of_days = 1;
	else
		sum_of_days += day_dist;
	return sum_of_days;
}
//------------------------------------Date--------------------------------------------

//------------------------------Date_to_Week_day---------------------------------------
//Converts specified date to a week day
week_day date_to_week_day(int day, int month, int year)
{
	int date[DATE_SIZE] = { day, month, year };
	int day_distance = calculate_date_distance(date);
	week_day ret_week_day = (week_day)(day_distance % 7);
	return ret_week_day;
}
//------------------------------Date_to_Weekday---------------------------------------

//------------------------------------Write-------------------------------------------
typedef enum
{
	january = 1, february, march, april, may, june,
	july, august, september, october, november, december
}month;

//Brute force printing. Every week day in calendar need to be calculated separately.
//This causes performance issuer as year grows larger, away from reference date.
void write(int year)
{
	bool leap = is_leap_year(year);
	char* week_day_names[] = {"Su","Mo", "Tu", "We", "Th", "Fr", "Sa"};
	char* current_week_day = "";
	
	//Upper Header/halv calendar
	printf("  %-10s\t  %-10s\t  %-10s\t  %-10s\t  %-10s\t  %-10s\n",
		"January", "February", "March", "April", "May", "June");
	for (int day = 1; day <= JAN; day++)
	{
		for (month j = january; j <= june; j++)
		{
			//If not leap year don't print 29:th feburuary
			if ((day == FEB_LEAP) && !leap && j == february)
			{
				printf("%-10c\t", ' ');
				continue;
			}

			//Don't print 30:th 31:st february
			if (((day == 30) || (day == 31)) && (j == february))
			{
				printf("%-10c\t", ' ');
				continue;
			}
			//Skip printing 31 if february, april or june
			if((day == 31) && (j == april || (j == june)))
				printf("%-10c\t", ' ');
			else
			{
				current_week_day = week_day_names[date_to_week_day(day, j, year)];
				printf("%-2d %-8s\t", day, current_week_day);
			}
		}
		printf("\n");
	}
	printf("\n");
	
	//Code repetition here, but is easier to implement that way than to write
	// separate logic for each halv. Since there are only two halves of calendar
	// this is consider to be acceptable in that case.
	
	//Lower Header/halv calendar
	printf("  %-10s\t  %-10s\t  %-10s\t  %-10s\t  %-10s\t  %-10s\n", 
		"July", "August", "September", "October", "November", "December");
	for (int day = 1; day <= JAN; day++)
	{
		for (month j = july; j <= december; j++)
		{
			//Skip printing 31 if september or november
			if ((day == JAN) && (j == september || (j == november)))
				printf("%-10s\t", "");
			else
			{
				current_week_day = week_day_names[date_to_week_day(day, j, year)];
				printf("%-2d %-8s\t", day, current_week_day);
			}
		}
		printf("\n");
	}
}

//------------------------------------Write-------------------------------------------

//------------------------------Alternative_Write-------------------------------------

//Helper function for improved printing.
// For a given day traverses each month and prints week day corresponding to it
// in cyclic week day array
void write_halv_calendar(week_day days[], int first_month_index, bool leap, char* header[]
	,month start_month, month end_month, char* week_day_names[])
{
	int month_strafe = 31;

	printf("\n");
	printf("  %-10s\t  %-10s\t  %-10s\t  %-10s\t  %-10s\t  %-10s\n",
		header[0], header[1], header[2], header[3], header[4], header[5]);
	char* current_day = "";
	int current_day_number = 1;
	int print_strafe;
	for (int day = 0; day < 31; day++)
	{
		print_strafe = first_month_index;
		for (month m = start_month; m <= end_month; m++)
		{
			if (day == 0 && m == january)
			{
				current_day = week_day_names[days[day + print_strafe]];
				printf("%-2d %-8s\t", current_day_number, current_day);
				print_strafe += month_strafe;
				continue;
			}
			//Fix 31:st for Feb, Apr, June, Sep, Nov
			if (current_day_number == 31)
				if ((m == february) || (m == april) || (m == june)
					|| (m == september) || (m == november))
					printf("%-10c\t", ' ');


			//Feburary special: 30:th and non-leap 29:th
			if (m == february)
				if (current_day_number == 30 || (current_day_number == 29 && !leap))
					printf("%-10c\t", ' ');

			//In other cases if current day is not same week day as previous day
			if (days[day + print_strafe] != days[day + print_strafe - 1])
			{
				current_day = week_day_names[days[day + print_strafe]];
				printf("%-2d %-8s\t", current_day_number, current_day);
			}

			print_strafe += month_strafe;

		}
		printf("\n");
		current_day_number++;
	}
}

// An alternative to brute force method. Only January first of given year is
// calculated. Then by going trough every other day cyclically assigns a
// week day to each day, with proper exeptions. Finaly calls funciton for printing havls
// halvs of calendar to get final result. Mostly a performance boost, that require
// constant increase in space complexity.
void alt_write(int year)
{
	const char* week_day_names[] = { "Su","Mo", "Tu", "We", "Th", "Fr", "Sa" };

	const int strafe = 31;

	//Check if year is a leap year
	bool leap = is_leap_year(year);

	//array holding all days in a year
	week_day days[372];

	//Calculate first January of current year
	week_day first_january = date_to_week_day(1, 1, year);
	
	//Initialize cyclic day setting
	days[0] = first_january;

	//Cyclically assign week day to each day
	for (int day = 1; day < 372; day++) 
	{
		//Manually patch special cases
		//31:st on required months
		if ((day == 31 + strafe - 1) || (day == 31 + 3 * strafe - 1)
			|| (day == 31 + 5 * strafe - 1) || (day == 31 + 8 * strafe - 1)
			|| (day == 31 + 10 * strafe - 1))
		{
			days[day] = days[day - 1];
			continue;
		}
		//30 feb && 29 on non-leap years
		if ((day == 31 + strafe - 2) || ((day == 31 + strafe - 3) && (!is_leap_year(year))))
		{
			days[day] = days[day - 1];
			continue;
		}

		days[day] = ((days[day - 1] + 1) % 7);
	}
	char* upper_header[] = {"January", "February", "March", "April", "May", "June"};
	char* lower_header[] = { "July", "August", "September", "October", "November", "December" };

	write_halv_calendar(days, 0, leap, upper_header, january, june, week_day_names);
	write_halv_calendar(days, 186, leap, lower_header, july, december, week_day_names);
}

//------------------------------Alternative_Write-------------------------------------


//------------------------------------Test--------------------------------------------

const long int pre_computed_day_distances[] = { 735599, 657326, 1};

//Test for calculating number of days between two dates. Final date is arbitrary
//starting date is always 01-01-0001. Values are compared against online calculator
//"https://www.thecalculatorsite.com/time/days-between-dates.php"
void day_distance_calculation_test()
{
	bool pass = true;
	
	int date[DATE_SIZE] = { 1,1,2015};
	pass = (calculate_date_distance(date) == pre_computed_day_distances[0]);
	
	int date_2[DATE_SIZE] = { 12, 9, 1800};
	pass = (calculate_date_distance(date_2) == pre_computed_day_distances[1]);

	int date_3[DATE_SIZE] = { 1, 1, 1};
	pass = (calculate_date_distance(date_3) == pre_computed_day_distances[2]);

	if (pass)
		printf("Day distance counting test: Passed\n");
	else
		printf("Day distance counting test: Failed\n");
}

// Testing for recognition of leap year
// "https://kalender-365.de/leap-years.php"
// "https://www.calendar.best/leap-years.html"
void leap_year_test()
{
	bool pass = true;

	pass = is_leap_year(1804);
	pass = is_leap_year(2112);
	pass = is_leap_year(2140);
	pass = is_leap_year(2400);

	pass = !is_leap_year(1921);
	pass = !is_leap_year(2249);
	pass = !is_leap_year(2645);
	pass = !is_leap_year(2991);

	if (pass)
		printf("Leap year recognition test: Passed\n");
	else
		printf("Leap year recognition test: Failed\n");
}

// Testing for calculation of week day from given date
// Values are compared against online calendar
// "https://www.timeanddate.com/calendar/?year=800&country=22"
//
void date_to_week_day_test()
{
	bool pass = true;

	//reference 
	pass = (date_to_week_day(1, 1, 1) == MONDAY);

	//year 318
	pass = (date_to_week_day(17, 6, 318) == MONDAY);
	pass = (date_to_week_day(28, 2, 318) == THURSDAY);
	pass = (date_to_week_day(28, 2, 318) == THURSDAY);
	pass = (date_to_week_day(4, 10, 318) == FRIDAY);

	//year 1882
	pass = (date_to_week_day(11, 5, 1882) == THURSDAY);
	pass = (date_to_week_day(30, 9, 1882) == SATURDAY);
	pass = (date_to_week_day(28, 2, 1882) == TUESDAY);
	pass = (date_to_week_day(3, 1, 1882) == TUESDAY);

	//year 2024 - 2026
	pass = (date_to_week_day(20, 10, 2026) == TUESDAY);
	pass = (date_to_week_day(18, 4, 2026) == SATURDAY);
	pass = (date_to_week_day(29, 2, 2024) == THURSDAY);
	pass = (date_to_week_day(31, 12, 2024) == TUESDAY);


	if (pass)
		printf("Date to week day conversion test: Passed\n");
	else
		printf("Date to week day conversion test: Failed\n");
}

//testing upper limit for year
// No valid reference online coud be found
//
void upper_limit_test()
{
	bool pass = true;
	
	int date[DATE_SIZE] = {1,1,YEAR_MAX};
	int date_2[DATE_SIZE] = { 31,12, YEAR_MAX };
	int date_3[DATE_SIZE] = { 31,12, YEAR_MAX + 1 };


	//Lower end
	pass = ((INT_MAX - calculate_date_distance(date)) > 0);
	//Upper end
	pass = ((INT_MAX - calculate_date_distance(date_2)) > 0);
	//A year beyond maximum
	pass = ((INT_MAX - calculate_date_distance(date_3)) > 0);
	
	if (pass)
		printf("Upper boundary date test: Passed\n");
	else
		printf("Upper boundary date test: Failed\n");
}

void test()
{
	day_distance_calculation_test();
	leap_year_test();
	date_to_week_day_test();
	upper_limit_test();
}
//------------------------------------Test--------------------------------------------
//#define TEST
#define PERFORMACE_TEST
int main()
{
#ifndef PERFORMACE_TEST
	int year = 0;
	printf("Enter a year in range [1, %d]: ", YEAR_MAX);
	scanf("%d", &year);
	printf("\n");
	printf("%38d\n", year);
	printf("\n");
	alt_write(year);

#else
	clock_t start, end;
	double cpu_time_used;
	start = clock();
	write(YEAR_MAX);
	end = clock();
	cpu_time_used = (double)(end - start) / CLOCKS_PER_SEC;
	printf("Brute force time used: %Lf\n", cpu_time_used);

	start = clock();
	alt_write(YEAR_MAX);
	end = clock();
	cpu_time_used = (double)(end - start) / CLOCKS_PER_SEC;
	printf("Alternative time used: %Lf\n", cpu_time_used);

#endif

#ifdef TEST
		test();
#endif
	return 0;
}
