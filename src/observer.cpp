#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

class Subject; // Forward declaration

/**
 * @brief 3. The Observer interface
 * Declares the update method, used by subjects.
 */
class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void update(const Subject& subject) = 0;
};

/**
 * @brief 1. The Subject interface
 * Manages observers and notifies them of changes.
 */
class Subject {
private:
    std::vector<IObserver*> observers_;

public:
    virtual ~Subject() = default;

    void attach(IObserver* observer) {
        observers_.push_back(observer);
    }

    void detach(IObserver* observer) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
    }

    void notify() {
        for (IObserver* observer : observers_) {
            observer->update(*this);
        }
    }
};

/**
 * @brief 2. The ConcreteSubject
 * Owns some important state and notifies observers when the state changes.
 */
class WeatherStation : public Subject {
private:
    float temperature_;
    float humidity_;

public:
    void setMeasurements(float temp, float humidity) {
        std::cout << "\nWeatherStation: New measurements received. Notifying observers..." << std::endl;
        temperature_ = temp;
        humidity_ = humidity;
        notify();
    }

    float getTemperature() const { return temperature_; }
    float getHumidity() const { return humidity_; }
};

/**
 * @brief 4. ConcreteObservers
 * React to the updates from the Subject they are attached to.
 */
class CurrentConditionsDisplay : public IObserver {
public:
    void update(const Subject& subject) override {
        // In a real scenario, we would use dynamic_cast for safety.
        const auto& station = static_cast<const WeatherStation&>(subject);
        std::cout << "CurrentConditionsDisplay: Temperature is " << station.getTemperature()
                  << "C and humidity is " << station.getHumidity() << "%." << std::endl;
    }
};

class StatisticsDisplay : public IObserver {
public:
    void update(const Subject& subject) override {
        std::cout << "StatisticsDisplay: (Imagine complex stats calculations here...)" << std::endl;
    }
};

// 5. Client
int main() {
    WeatherStation station;
    CurrentConditionsDisplay current_display;
    StatisticsDisplay stats_display;

    station.attach(&current_display);
    station.attach(&stats_display);

    station.setMeasurements(25.0f, 65.0f);
    station.setMeasurements(28.5f, 70.0f);

    std::cout << "\nDetaching statistics display." << std::endl;
    station.detach(&stats_display);

    station.setMeasurements(22.0f, 90.0f);

    return 0;
}
