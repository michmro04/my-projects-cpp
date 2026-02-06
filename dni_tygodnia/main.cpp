//Program pobierajacy dane o roku, miesiacu i dniu, a wyswietlajacy jaki by³ to dzien tygodnia.

#include <iostream>
#define LEAPYEAR 366
#define COMMONYEAR 365

using namespace std;

bool leapyear(int& year) {
	if (year % 4 == 0 && year % 100 != 0 || (year % 400 == 0)) return true;
	else return false;
}

bool correctMonth(int &month) {
	if (month >= 1 && month <= 12) return true;
	else return false;
}

bool correctDay(int &day, int &month, int &year) {
	if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
		if (day >= 1 && day <= 31) return true;
		else return false;
	}
	else if (month == 2) {
		if (leapyear(year) && (day >= 1 && day <= 29)) return true;
		else if (day >= 1 && day <= 28) return true;
		else return false;
	}
	else if (month == 4 || month == 6 || month == 9 || month == 11) {
		if (day >= 1 && day <= 30) return true;
		else return false;
	}
	else return false;
}

void whichMonth(int& month) {
	if (month == 1) 
		cout << "January";
	else if (month == 2)
		cout << "February";
	else if (month == 3)
		cout << "March";
	else if (month == 4)
		cout << "April";
	else if (month == 5)
		cout << "May";
	else if (month == 6)
		cout << "July";
	else if (month == 7)
		cout << "June";
	else if (month == 8)
		cout << "August";
	else if (month == 9)
		cout << "September";
	else if (month == 10)
		cout << "October";
	else if (month == 11)
		cout << "November";
	else if (month == 12)
		cout << "December";
}

void whichDay(int& sum) {
	if (sum % 7 == 5) {
		cout << "Modnay";
	}
	else if (sum % 7 == 6) {
		cout << "Thusday";
	}
	else if (sum % 7 == 0) {
		cout << "Wednesday";
	}
	else if (sum % 7 == 1) {
		cout << "Thursday";
	}
	else if (sum % 7 == 2) {
		cout << "Friday";
	}
	else if (sum % 7 == 3) {
		cout << "Saturday";
	}
	else if (sum % 7 == 4) {
		cout << "Sunday";
	}
	cout << '.' << endl;
}

void sprawdzCzyWigilia(int& month, int& day) {
	if (month == 12 && day == 24) {
		cout << "Wtedy byla Wigilia" << endl;
	}
}

void count(int &year, int &month, int &day) {

	int sum=0;

	for (int i = 0; i < year; i++) {
		if (i % 4 == 0 && i % 100 != 0 || (i % 400 == 0)) {
			sum += LEAPYEAR;
		}
		else sum += COMMONYEAR;
	}

	for (int i = 0; i < month; i++) {
		if (i == 1 || i == 3 || i == 5 || i == 7 || i == 8 || i == 10 || i == 12) {
			sum += 31;
		}
		else if (leapyear(year) && i == 2) {
			sum += 29;
		}
		else if (i == 2) {
			sum += 28;
		}
		else {
			sum += 30;
		}
	}

	sum += day;
	whichMonth(month);
	cout << " " << day << ", " << year << ", was a ";
	whichDay(sum);
	sprawdzCzyWigilia(month, day);
}

void reading(int &year, int &month, int &day) {
	cout << "Give me:" << endl;
	cout << "Year: ";
	cin >> year;
	do {
		cout << "Month: ";
		cin >> month;
		if (!correctMonth(month)) {
			cout << "Bad value!" << endl;
		}
	} while (!correctMonth(month));
		
	do {
		cout << "Day: ";
		cin >> day;
		if (!correctDay(day, month, year)) {
			cout << "Bad value!" << endl;
		}
	} while (!correctDay(day, month, year));
	
	count(year, month, day);
	cout << "End - e, Continue - any else." << endl;
}

int main() {

	int year, month, day;
	char condition;

	do {
		reading(year, month, day);
		
		cin >> condition;
			if (condition == 'e') return 0;
		cout << endl;
	} while (condition != 'e');
	return 0;
}