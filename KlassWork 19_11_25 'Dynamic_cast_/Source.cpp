/*Створити базовий клас та його нащадків
Використати dynamic_cast
Базовий клас Vechicle
describe() = 0
Нащадки
Car(maxSpeed), getMaxSpeed()
Bicycle(maxSpeed), getMaxSpeed()
Bus
В функції main зробити вектор з типов Vechicle*
в циклі звернутись до describe()
і до метода getMaxSpeed()
якщо об'єкт немає такого метода
то вивести у консоль повідомлення "Speed not available"*/
#include <iostream>
#include <vector>
using namespace std;
// Базовий абстрактний клас Vehicle
class Vechicle {
public:
	// Чисто віртуальна функція describe() робить клас абстрактним
	virtual void describe() = 0;
	// Віртуальний деструктор для коректного видалення об'єктів через вказівник на базовий клас
	virtual ~Vechicle() {}
};
// Нащадок Car
class Car : public Vechicle {
private:
	int maxSpeed;
public:
	Car(int speed) : maxSpeed(speed) {}
	void describe() override {
		cout << "This is a car." << endl;
	}
	int getMaxSpeed() {
		return maxSpeed;
	}
};
// Нащадок Bicycle
class Bicycle : public Vechicle {
private:
	int maxSpeed;
public:
	Bicycle(int speed) : maxSpeed(speed) {}
	void describe() override {
		cout << "This is a bicycle." << endl;
	}
	int getMaxSpeed() {
		return maxSpeed;
	}
};
// Нащадок Bus
class Bus : public Vechicle {
public:
	void describe() override {
		cout << "This is a bus." << endl;
	}
};
int main() {
	// Вектор вказівників на базовий клас Vehicle
	vector<Vechicle*> vehicles;
	// Додавання об'єктів різних типів до вектора
	vehicles.push_back(new Car(200));
	vehicles.push_back(new Bicycle(30));
	vehicles.push_back(new Bus());

	// Ітерація по вектору та виклик describe() і getMaxSpeed()
	for (Vechicle* v : vehicles) {
		// Виклик поліморфного методу describe()
		v->describe();
		// Спроба динамічного приведення типу для виклику getMaxSpeed()
		if (Car* car = dynamic_cast<Car*>(v)) {
			cout << "Max Speed: " << car->getMaxSpeed() << " km/h" << endl;
			// Якщо приведення до Car не вдалося, спробувати приведення до Bicycle*
		}
		else if (Bicycle* bicycle = dynamic_cast<Bicycle*>(v)) {
			cout << "Max Speed: " << bicycle->getMaxSpeed() << " km/h" << endl;
		}
		else {
			// Якщо об'єкт не є ні Car, ні Bicycle (наприклад, Bus)
			cout << "Speed not available" << endl;
		}
	}
	for (Vechicle* v : vehicles) {
		delete v;
	}
	return 0;
}