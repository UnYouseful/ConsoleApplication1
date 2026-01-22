#pragma once
#include <iostream>
#include <iomanip>

using namespace std;

struct STperson
{
	int ID;
	string name;
	string email;
};

class Person {

private:
	int _ID = 0;
	string _Firstname = "";
	string _Lastname = "";
	string _email = "";
	string _phone = "";


public:


	Person(int ID, string Firstname, string Lastname, string email, string phone) {
		_ID = ID;
		_Firstname = Firstname;
		_Lastname = Lastname;
		_email = email;
		_phone = phone;
	}

	void SetFirstname(string firstname) {
		_Firstname = firstname;
	}
	void SetLastname(string lastname) {
		_Lastname = lastname;
	}
	void Setemail(string email) {
		_email = email;
	}
	void Setphone(string phone) {
		_phone = phone;
	}
	int GetID() {
		return _ID;
	}
	string GetFirstname() {
		return _Firstname;
	}
	string GetLastname() {
		return _Lastname;
	}
	string GetEmail() {
		return _email;
	}
	string GetPhone() {
		return _phone;
	}
	string GetFullName() {
		string FullName = GetFirstname() + " " + GetLastname();
		return FullName;
	}
	void SendEmail(string Subject, string Body) {
		cout << "The following message sent successfully to email: " << _email << endl;
		cout << "Subject: " << Subject << endl;
		cout << "Body: " << Body << endl << endl;
	}
	void SendSMS(string Body) {
		cout << "The following SMS sent successfully to Phone: " << _phone << endl;
		cout << Body << endl << endl;

	}
	void print() {

		cout << "Info: \n__________________" << endl;
		cout << setw(9) << left << "ID" << ": " << GetID() << endl;
		cout << setw(9) << "FirstName" << ": " << GetFirstname() << endl;
		cout << setw(9) << "Lastname" << ": " << GetLastname() << endl;
		cout << setw(9) << "Fullname" << ": " << GetFullName() << endl;
		cout << setw(9) << "Email" << ": " << GetEmail() << endl;
		cout << setw(9) << "Phone" << ": " << GetPhone() << endl;
		cout << "__________________" << endl << endl;
	}
	friend class Employee;
};