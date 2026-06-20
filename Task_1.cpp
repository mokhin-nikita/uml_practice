#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <fstream>
#include <string>
#include <cmath>
#include <memory>
using namespace std;
#pragma region Task_1
class BankAccount {
    string owner;
    double balance;
    static void check(double a) noexcept {
        assert(a >= 0);
    }
public:
    BankAccount(const string& o, double b = 0.) : owner(o), balance(b) {}
    void deposit(double amount) {
        check(amount);
        balance += amount;
    }
    double getBalance() const {
        return balance;
    }
    bool withDraw(double amount) {
        check(amount);
        if (balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }
};
#pragma endregion
#pragma region Task_2
class Shape {
public:
    virtual double area() = 0;
};
class Triangle {
    int a, b, c;
public:
    Triangle(int a_, int b_, int c_) : a(abs(a_)), b(abs(b_)), c(abs(c_)) {}
    double area() const {
        double p = (a + b + c) / 2.;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }
};
class Rectangle {
    int width, height;
public:
    Rectangle(int w, int h) : width(abs(w)), height(abs(h)) {}

    double area() const {
        return width * height;
    }
};
class Square {
    int size;
public:
    Square(int s) : size(abs(s)) {}

    double area() const {
        return pow(size, 2);
    }
};
#pragma endregion
#pragma region Task_5
class Bird {
    string name;
public:
    Bird(const string& n) : name(n){}
    virtual ~Bird() = default;
};
class Flyable {
public:
    virtual void fly() = 0;
};
class Sparrow : public Bird, public Flyable {
public:
    Sparrow(const string& n) : Bird(n) {}
    void fly() {

    }
};
class Penguin : public Bird {
public:
    Penguin(const string& n) : Bird(n) {}
};
#pragma endregion
#pragma region Task_6
class Eatable {
public:
    virtual void eat() = 0;
};
class Sleepable {
public:
    virtual void sleep() = 0;
};
class Worker {
public:
    virtual void work() = 0;
};
class HumanWorker : public Worker, public Eatable, public Sleepable {
public:
    void work() {}
    void eat() {}
    void sleep() {}
};
class RobotWorker : public Worker {
public:
    void work() {}
};
#pragma endregion
#pragma region Task_3
class StudentReport {
    vector<double> grades;
public:
    void addGrade(double grade) {
        grades.push_back(grade);
    }
    const vector<double>& getGrades() const {
        return grades;
    }
    double calculateAverage() const {
        if (grades.empty()) return 0.0;
        double sum = accumulate(grades.begin(), grades.end(), 0.0);
        return sum / (double)grades.size();
    }
};
class ReportPrinter {
public:
    static void printToConsole(const StudentReport& report) {
        cout << "Grades: ";
        for (double g : report.getGrades()) {
            cout << g << " ";
        }
        cout << endl << "Average: " << fixed << setprecision(2)
            << report.calculateAverage() << endl;
    }
};
class ReportSaver {
public:
    static void saveToFile(const StudentReport& report, const string& filename) {
        ofstream file(filename);
        if (file.is_open()) {
            file << "Grades: ";
            for (double g : report.getGrades()) {
                file << g << " ";
            }
            file << endl << "Average: " << fixed << setprecision(2)
                << report.calculateAverage() << endl;
            file.close();
            cout << "File successfully saved" << endl;
        }
        else {
            cout << "File may not save" << endl;
        }
    }
};
#pragma endregion
#pragma region Task_4
class DiscountStartegy {
public:
    virtual ~DiscountStartegy() = default;
    virtual double apply(double price) const = 0;
};
class RegularDiscount : public DiscountStartegy {
private:
    double discountRate;
public:
    RegularDiscount(double rate) : discountRate(rate) {}
    double apply(double price) const {
        return price * (1.0 - discountRate);
    }
};
class StudentDiscount : public DiscountStartegy {
    double fixedAmount;
public:
    StudentDiscount(double amount) : fixedAmount(amount) {}
    double apply(double price) const {
        return (price > fixedAmount) ? price - fixedAmount : 0.0;
    }
};
class LoyaltyDiscount : public DiscountStartegy {
    double threshold, discountRate;
public:
    LoyaltyDiscount(double thresh, double rate)
        : threshold(thresh), discountRate(rate) { }
    double apply(double price) const {
        if (price >= threshold) {
            return price * (1.0 - discountRate);
        }
        return price;
    }
};
class PriceCalculator {
    const DiscountStartegy& strategy;
public:
    PriceCalculator(const DiscountStartegy& strat) : strategy(strat) {}

    double calculatePrice(double basePrice) const {
        return strategy.apply(basePrice);
    }
};
class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const string& message) = 0;

};
class FileLogger : public ILogger {
public:
    void log(const string& message) {
        cout << "[FILE LOG]" << message << endl;
    }
};
class ConsoleLogger : public ILogger {
public:
    void log(const string& message) {
        cout << "[CONSOLE LOG]" << message << endl;
    }
};
class OrderService {
    unique_ptr<ILogger> logger;
public:
    OrderService(unique_ptr<ILogger> logger_impl)
        : logger(move(logger_impl)) { }
    void placeOrder(int orderId) {
        cout << "Order #" << orderId << " took" << endl;
        logger->log("Order #" + to_string(orderId) + " took");
    }
};
#pragma endregion
int main()
{
    
}