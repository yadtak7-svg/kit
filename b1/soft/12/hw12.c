#define TRUE              -1
#define FALSE             0
#define MINYEAR           2021
#define MAXYEAR           2031
#define HOLIDAYNAMELENGTH 50
#define FIX               0
#define HAPPY             1

#include <stdio.h>

typedef struct {
    int year;
    int month;
    int day;
} date_t;

typedef struct {
    int type;
    int end_year;
    int start_year;
    int month;
    int day_or_week;
    char *name;
} holiday_t;

char *monthname[] = { "", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
char *dayweekname[]={"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
int  happymondays[][2] = { {1,2}, {7,3}, {9,3}, {10,2}, {0,0} };

int   isvaliddate(date_t d);
char *getholidayname(date_t d);
char *getdaysuffix(int day);
int   getdayweek(date_t d);
int   getweeks(int day);
int  ishappymonday(date_t d);

int main( int argc, char *argv[] )
{
    date_t today;

    printf("Type year, month and day and Enter.:");
    fflush(stdout);
    if(scanf("%d %d %d", &(today.year), &(today.month), &(today.day))!=3 || !isvaliddate(today) ) {
        printf("Error. Illegal date.\n");
        return -1;
    }

    printf("Today is the %d%s of %s, %s, %d. It is %s.\n", today.day,getdaysuffix(today.day),dayweekname[getdayweek(today)], monthname[today.month], today.year, getholidayname(today) );
    return 0;
}

int isvaliddate(date_t d)
{
    int y = d.year;
    
    static int daynum[]={0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    // date_t day229={d.year,2,29}, day301={d.year,3,1};

    if((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
        daynum[2] = 29;
    }

    if(daynum[d.month] >= d.day && d.month > 0 && d.month < 13) {
        return TRUE;
    } else {
        return FALSE;
    }
}

int getweeks(int d)
{
	return ((d-1)/7+1);
}


int getdayweek(date_t d)
{ 
	int y = d.year;
    int m = d.month;
    int d_ = d.day;
    if((m==1) || (m==2)) {
		y-=1; m+=12;
	}
	return (y+y/4-y/100+y/400+(13*m+8)/5+d_)%7;
	/* return a day of the week in figures (sun:0, mon:1, ...) */ 
}


char *getholidayname(date_t d)
{
    static holiday_t holidays[] = {
        {FIX, MAXYEAR, 1948, 1, 1, "New Year's Day" },
        {FIX, MAXYEAR, 1967, 2,11, "National Foundation Day" },
        {FIX, MAXYEAR, 2007, 4,29, "Showa Day" },
        {FIX, MAXYEAR, 1949, 5, 3, "Constitution Day" },
        {FIX, MAXYEAR, 2007, 5, 4, "Greenery Day" },
        {FIX, MAXYEAR, 2016, 8,11, "Mountain Day" },
        {FIX, MAXYEAR, 1949, 5, 5, "Chilfren's Day" },
        {FIX, MAXYEAR, 1948,11, 3, "Culture Day" },
        {FIX, MAXYEAR, 1948,11,23, "Labor Thanksgiving Day" },
        {-1  ,       0,    0, 0, 0, "No holiday"},
        {1  , MAXYEAR,    0, 1, 2, "Coming of Age Day" },
        {1  , MAXYEAR,    0, 7, 3, "Sea day" },
        {1  , MAXYEAR,    0, 9, 3, "Respect for the Aged Day" },
        {1  , MAXYEAR,    0,10, 2, "sports day" },
        {-1  ,       0,    0, 0, 0, "No Holiday" },
        
    };

    holiday_t *ph;

    for(ph=holidays; ph->type != -1; ph++) {
        if( d.year >= ph->start_year && d.year <= MAXYEAR && d.day == ph->day_or_week && d.month == ph->month ) {
            return ph->name;
        }
    }
    if(getdayweek(d) != 1) return ph->name;

    for(++ph; ph->type == 1; ph++) {
        if( d.year >= ph->start_year && d.year <= MAXYEAR && getweeks(d.day) == ph->day_or_week && d.month == ph->month ) {
            break;
        }
    }
    return ph->name;


}


char *getdaysuffix(int day)
{
    static char *suffix[]={"th", "st", "nd", "rd" };
    int last_1_digit = day % 10;

    switch(last_1_digit) {
        case 1:
        case 2:
        case 3:
            return suffix[last_1_digit];
            break;
    }
    return suffix[0];
}