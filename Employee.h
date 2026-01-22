#pragma once
#include <iostream>
using namespace std;
#include "Person.h"
class Employee : public Person { //this class inherits from person

	int _salary;
	string _dept;
	string _title;

public:

	Employee(int ID, string Firstname, string Lastname, string email, string phone, int salary, string dept, string title)
		: Person(ID, Firstname, Lastname, email, phone) {

		_salary = salary;
		_title = title;
		_dept = dept;

	}


	void SetTitle(string title) {
		_title = title;
	}
	void setdept(string dept) {
		_dept = dept;
	}
	void setsalary(int salary) {
		_salary = salary;
	}
	string Gettitle() {
		return _title;
	}
	string GetDept() {
		return _dept;
	}
	int GetSalary() {
		return _salary;
	}
	

};

