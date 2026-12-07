# Calendar printer (C)

Prints a full Gregorian calendar for any year from 1 to 5 867 441.
Written as lab 3 in DT555B Programming in C at Kristianstad University 2026.
The report in this repo Lab3_Repport.pdf covers the design, tests and
a performance comparison.

First rows of the output for 2026:

    January      February     March        April        May          June
    1  Th        1  Su        1  Su        1  We        1  Fr        1  Mo
    2  Fr        2  Mo        2  Mo        2  Th        2  Sa        2  Tu
    3  Sa        3  Tu        3  Tu        3  Fr        3  Su        3  We

## How it works
- **Weekday of a date:** count the days from 1 January 0001 (a Monday) to the
  date, then take the result modulo 7. The Gregorian leap-year rules are
  applied to all years, including those before 1582.
- **Two ways to print the calendar:**
  1. *Brute force:* work out the weekday of every date separately.
  2. *Alternative:* work out the weekday of 1 January once, then fill an
     array of 12 x 31 slots one day at a time. Days that don't exist
     (31 April, 30 February and so on) repeat the previous weekday, so the
     days after them stay aligned.
- **Year limit:** the largest year is `INT_MAX / 366`, which keeps the day
  count inside a normal `int`.

## Performance
At the largest year, brute force took [38.7 s] and the alternative [0.2 s]
on my computer.

## Notes
- Input is assumed to be a valid year (no input checking), as the lab sheet allowed.
- Tests compare day counts, leap years and weekdays against online
  calculators and calendars (listed in the report).
- Written for a course and developed locally on Windows; added to GitHub afterwards,
  so the history is a single upload. [adjust if true]
- Ideas for improvement are in the report: a more compact array layout,
  a larger integer type for a wider year range, and less repeated code.
