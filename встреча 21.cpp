#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Employer {
protected:
    string name;
    int age;
    double salary;

public:
    Employer(const string& empName, int empAge, double empSalary)
        : name(empName), age(empAge), salary(empSalary) {
    }
    virtual ~Employer() {}

    virtual void Print() const = 0;
    virtual string getPosition() const = 0;

    string getName() const { return name; }
    int getAge() const { return age; }
    double getSalary() const { return salary; }
};

class President : public Employer {
private:
    string company;
    int yearsInPosition;

public:
    President(const string& name, int age, double salary,
        const string& comp, int years)
        : Employer(name, age, salary), company(comp), yearsInPosition(years) {
    }

    void Print() const override {
        cout << "Президент: " << name << ", " << age << " лет, $" << salary
            << ", Компания: " << company << ", Опыт: " << yearsInPosition << " лет" << endl;
    }

    string getPosition() const override {
        return "Президент (" + company + ")";
    }
};

class Manager : public Employer {
private:
    string department;
    int teamSize;

public:
    Manager(const string& name, int age, double salary,
        const string& dept, int teamSize)
        : Employer(name, age, salary), department(dept), teamSize(teamSize) {
    }

    void Print() const override {
        cout << "Менеджер: " << name << ", " << age << " лет, $" << salary
            << ", Отдел: " << department << ", Команда: " << teamSize << " чел." << endl;
    }

    string getPosition() const override {
        return "Менеджер (" + department + ")";
    }
};

class Worker : public Employer {
private:
    string specialization;
    string shift;

public:
    Worker(const string& name, int age, double salary,
        const string& spec, const string& workShift = "Дневная")
        : Employer(name, age, salary), specialization(spec), shift(workShift) {
    }

    void Print() const override {
        cout << "Рабочий: " << name << ", " << age << " лет, $" << salary
            << ", Спец.: " << specialization << ", Смена: " << shift << endl;
    }

    string getPosition() const override {
        return "Рабочий (" + specialization + ")";
    }
};

int main() {
    President p("Иван Петров", 55, 150000.0, "GlobalCorp", 10);
    Manager m("Анна Сидорова", 35, 75000.0, "Продажи", 12);
    Worker w("Дмитрий Иванов", 28, 45000.0, "Сварщик", "Ночная");

    vector<Employer*> employees;
    employees.push_back(&p);
    employees.push_back(&m);
    employees.push_back(&w);

    for (const auto& emp : employees) {
        emp->Print();
        cout << "Должность: " << emp->getPosition() << "\n" << endl;
    }

    return 0;
}
