#include <iostream>
#include <string>

// ---------- PA0201: Create child classes with extended parent class functionalities (Inheritance) ----------
class Employee // parent class
{
protected: // protected so child classes can access it directly, unlike private
    std::string name;
    double baseSalary;

public:
    Employee(std::string n, double salary) : name(n), baseSalary(salary) {}

    virtual void displayInfo() // virtual, so children can override this
    {
        std::cout << "Employee: " << name << ", Base Salary: " << baseSalary << std::endl;
    }
};

class Manager : public Employee // child class - inherits everything from Employee, then adds more
{
public:
    double bonus; // additional attribute not present in the parent

    Manager(std::string n, double salary, double b) : Employee(n, salary), bonus(b) {}

    void approveLeave() // additional behaviour only Managers have
    {
        std::cout << name << " approved a leave request." << std::endl;
    }

    void displayInfo() override // overrides parent's version to include the bonus
    {
        std::cout << "Manager: " << name << ", Salary: " << baseSalary
                   << ", Bonus: " << bonus << std::endl;
    }
};

// ---------- PA0202: Instantiate an object and encapsulate the data and methods in that object (Encapsulation) ----------
class BankAccount
{
private: // private - hides internal data from direct outside access, protecting it
    double balance;

public:
    BankAccount(double initialBalance) : balance(initialBalance) {}

    // controlled access via methods, instead of exposing 'balance' directly
    void deposit(double amount)
    {
        if (amount > 0)
            balance += amount;
    }

    void withdraw(double amount)
    {
        if (amount > 0 && amount <= balance)
            balance -= amount;
        else
            std::cout << "Invalid withdrawal amount." << std::endl;
    }

    double getBalance() // the only way to read the private balance from outside
    {
        return balance;
    }
};

// ---------- PA0203: Design objects to share behaviours (Polymorphism) ----------
class Shape
{
public:
    virtual void draw() // virtual function - allows each shape to define its own version
    {
        std::cout << "Drawing a generic shape." << std::endl;
    }
};

class Circle : public Shape
{
public:
    void draw() override // shares the same method name/behaviour concept, but acts differently
    {
        std::cout << "Drawing a circle." << std::endl;
    }
};

class Triangle : public Shape
{
public:
    void draw() override
    {
        std::cout << "Drawing a triangle." << std::endl;
    }
};

// ---------- PA0204: Establish a Has-A relationship between two classes (Aggregation) ----------
class Engine
{
public:
    int horsepower;
    Engine(int hp) : horsepower(hp) {}
};

class Car
{
public:
    std::string model;
    Engine engine; // Car "has-a" Engine - aggregation - Car is composed of an Engine object

    Car(std::string m, int hp) : model(m), engine(hp) {}

    void displayCarInfo()
    {
        std::cout << "Car: " << model << ", Engine HP: " << engine.horsepower << std::endl;
    }
};

int main()
{
    // ---------- PA0201: Inheritance ----------
    std::cout << "--- PA0201: Inheritance ---" << std::endl;
    Manager mgr("Thato", 25000, 5000); // Manager object, inherits from Employee
    mgr.displayInfo(); // overridden version runs
    mgr.approveLeave(); // additional behaviour only Manager has

    // ---------- PA0202: Encapsulation ----------
    std::cout << "\n--- PA0202: Encapsulation ---" << std::endl;
    BankAccount account(1000); // balance is private - can't be accessed directly from outside
    account.deposit(500);
    account.withdraw(200);
    std::cout << "Account balance (accessed via method): " << account.getBalance() << std::endl;

    // ---------- PA0203: Polymorphism ----------
    std::cout << "\n--- PA0203: Polymorphism ---" << std::endl;
    Shape* shapes[2]; // array of pointers to the base class
    shapes[0] = new Circle();
    shapes[1] = new Triangle();

    for (int i = 0; i < 2; i++)
    {
        shapes[i]->draw(); // same method call, different behaviour depending on actual object type
    }

    // cleanup
    delete shapes[0];
    delete shapes[1];

    // ---------- PA0204: Aggregation (Has-A relationship) ----------
    std::cout << "\n--- PA0204: Aggregation ---" << std::endl;
    Car myCar("Toyota Corolla", 150); // Car object that "has" an Engine object inside it
    myCar.displayCarInfo();

    return 0;
}