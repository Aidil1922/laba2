#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <locale.h>

class Car
{
private:
    std::string brand;     
    std::string model;     
    std::string plate;     
    double      price;     
    int         year;      
    double      mileage;   

public:
    
    Car()
        : brand(""), model(""), plate(""), price(0.0), year(0), mileage(0.0) {
    }

    
    Car(const std::string& brand,
        const std::string& model,
        const std::string& plate,
        double            price,
        int               year,
        double            mileage)
        : brand(brand),
        model(model),
        plate(plate),
        price(price),
        year(year),
        mileage(mileage) {
    }
    void setBrand(const std::string& b) { brand = b; }
    void setModel(const std::string& m) { model = m; }
    void setPlate(const std::string& p) { plate = p; }
    void setPrice(double p) { price = p; }
    void setYear(int y) { year = y; }
    void setMileage(double km) { mileage = km; }

    // Геттеры (для сортировки и вывода)
    const std::string& getBrand()  const { return brand; }
    const std::string& getModel()  const { return model; }
    const std::string& getPlate()  const { return plate; }
    double             getPrice()  const { return price; }
    int                getYear()   const { return year; }
    double             getMileage()const { return mileage; }

    void addTrip(double distanceKm)
    {
        mileage += distanceKm;
    }

    bool serialize() const
    {
        return serialize("car.dat");
    }

    bool deserialize()
    {
        return deserialize("car.dat");
    }

    bool serialize(const std::string& filename) const
    {
        std::ofstream ofs(filename);
        if (!ofs)
            return false;
        ofs << brand << "\n"
            << model << "\n"
            << plate << "\n"
            << price << "\n"
            << year << "\n"
            << mileage << "\n";

        return true;
    }

    bool deserialize(const std::string& filename)
    {
        std::ifstream ifs(filename);
        if (!ifs)
            return false;

        std::string b, m, p;
        double pr;
        int    y;
        double km;

        if (!std::getline(ifs, b)) return false;
        if (!std::getline(ifs, m)) return false;
        if (!std::getline(ifs, p)) return false;
        if (!(ifs >> pr))         return false;
        if (!(ifs >> y))          return false;
        if (!(ifs >> km))         return false;

        brand = b;
        model = m;
        plate = p;
        price = pr;
        year = y;
        mileage = km;

        return true;
    }

    // Вывод информации об автомобиле
    void print() const
    {
        std::cout << std::left << std::setw(10) << brand
            << std::setw(10) << model
            << std::setw(10) << plate
            << std::setw(8) << year
            << std::setw(10) << price
            << std::setw(10) << mileage
            << "\n";
    }
};

// Генерация случайного расстояния для поездки (например, 100–1000 км)
double randomDistance(double minKm = 100.0, double maxKm = 1000.0)
{
    double r = static_cast<double>(std::rand()) / RAND_MAX;
    return minKm + r * (maxKm - minKm);
}

int main()
{
    setlocale(LC_ALL, "Russian");
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Car cars[3];

    cars[0].setBrand("Toyota");
    cars[0].setModel("Camry");
    cars[0].setPlate("A123BC");
    cars[0].setPrice(15000.0);
    cars[0].setYear(2010);
    cars[0].setMileage(120000.0);

    cars[1].setBrand("BMW");
    cars[1].setModel("X5");
    cars[1].setPlate("B456CD");
    cars[1].setPrice(32000.0);
    cars[1].setYear(2015);
    cars[1].setMileage(80000.0);

    cars[2].setBrand("Lada");
    cars[2].setModel("Vesta");
    cars[2].setPlate("C789DE");
    cars[2].setPrice(9000.0);
    cars[2].setYear(2012);
    cars[2].setMileage(60000.0);
    Car* carHeap = new Car("Audi", "A6", "D111EE", 28000.0, 2018, 50000.0);
    const int TRIPS = 3;

    for (int t = 0; t < TRIPS; ++t)
    {
        for (int i = 0; i < 3; ++i)
        {
            double dist = randomDistance();
            cars[i].addTrip(dist);
        }
        double distHeap = randomDistance();
        carHeap->addTrip(distHeap);
    }
    cars[0].serialize("car1.txt");
    Car carLoaded;
    carLoaded.deserialize("car1.txt");
    std::vector<Car> allCars;
    allCars.reserve(4);
    allCars.push_back(cars[0]);
    allCars.push_back(cars[1]);
    allCars.push_back(cars[2]);
    allCars.push_back(*carHeap);
    std::sort(allCars.begin(), allCars.end(),
        [](const Car& a, const Car& b)
        {
            bool a_newer = (a.getYear() >= 2011);
            bool b_newer = (b.getYear() >= 2011);

            if (a_newer != b_newer)
            {
                // те, что с годом >= 2011, должны быть раньше
                return a_newer > b_newer;
            }
            // в рамках одной группы — по пробегу по убыванию
            return a.getMileage() > b.getMileage();
        });

    // 7) Вывод результата
    std::cout << std::left
        << std::setw(10) << "брэнд"
        << std::setw(10) << "модель"
        << std::setw(10) << "номер"
        << std::setw(8) << "год"
        << std::setw(10) << "цена"
        << std::setw(10) << "пробег"
        << "\n";

    std::cout << std::string(58, '-') << "\n";

    for (const auto& c : allCars)
    {
        c.print();
    }
    delete carHeap;

    return 0;
}
