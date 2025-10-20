#include <iostream>
#include <windows.h>



int gsd(int a, int b) {
	while (b != 0) {
		int temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}

class Fraction
{
private:
	int numerator_;
	int denominator_;

public:
	Fraction(int numerator, int denominator)
	{
		numerator_ = numerator;
		denominator_ = denominator;
		reduce();
	}
	void reduce() {
		int divisor = gsd(abs(numerator_), abs(denominator_));
		numerator_ /= divisor;
		denominator_ /= divisor;

	}

	Fraction operator+(const Fraction& other) const {
		int new_numerator = numerator_ * other.denominator_ + other.numerator_ * denominator_;
		int new_denominator = denominator_ * other.denominator_;
		return Fraction(new_numerator, new_denominator);

	}

	Fraction operator-(const Fraction& other) const {
		int new_numerator = numerator_ * other.denominator_ - other.numerator_ * denominator_;
		int new_denominator = denominator_ * other.denominator_;
		return Fraction(new_numerator, new_denominator);

	}

	Fraction operator*(const Fraction& other) const {
		int new_numerator = numerator_ *  other.numerator_;
		int new_denominator = denominator_ * other.denominator_;
		return Fraction(new_numerator, new_denominator);

	}

	Fraction operator/(const Fraction& other) const {
		int new_numerator = numerator_ * other.denominator_;
		int new_denominator = denominator_ * other.numerator_;
		return Fraction(new_numerator, new_denominator);

	}

	Fraction& operator++() {
		numerator_ += denominator_;
		reduce();
		return *this;

	}

	Fraction& operator--(int) {
		Fraction temp = *this;
		numerator_ -= denominator_;
		reduce();
		return temp;

	}

	friend std::ostream& operator<<(std::ostream& os, const Fraction& fraction);

};

std::ostream& operator<<(std::ostream& os, const Fraction& fraction) {
	os << fraction.numerator_ << "/" << fraction.denominator_;
	return os;
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int num1, den1, num2, den2;

	std::cout << "¬ведите числитель дроби 1: ";
	std::cin >> num1;
	std::cout << "¬ведите знаменатель дроби 1: ";
	std::cin >> den1;
	std::cout << "¬ведите числитель дроби 2: ";
	std::cin >> num2;
	std::cout << "¬ведите знаменатель дроби 2: ";
	std::cin >> den2;

	Fraction f1(num1, den1);
	Fraction f2(num2, den2);

	std::cout << f1 << " + " << f2 << " = " << f1 + f2 << std::endl;
	std::cout << f1 << " - " << f2 << " = " << f1 - f2 << std::endl;
	std::cout << f1 << " * " << f2 << " = " << f1 * f2 << std::endl;
	std::cout << f1 << " / " << f2 << " = " << f1 / f2 << std::endl;
	std::cout << "++" << f1 << " * " << f2 << " = " << ++f1 * f2 << std::endl;
	std::cout << "«начение дроби 1 = " << f1 << std::endl;
	std::cout << f1 << "-- * " << f2 << " = " << f1-- * f2 << std::endl;
	std::cout << "«начениe дроби 1 = " << f1 << std::endl;

	return EXIT_SUCCESS;
}