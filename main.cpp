#include <iostream>
#include <fstream>
#include <string>

using namespace std;

//================ ABSTRACT CLASS =================

class WeatherData
{
protected:
    string city;
    float temperature;

public:
    virtual void input() = 0;
    virtual void display() = 0;
    virtual string getData() = 0;

    virtual ~WeatherData() {}
};

//================ CURRENT WEATHER =================

class CurrentWeather : public WeatherData
{
private:
    float humidity;
    float windSpeed;

public:
    void input() override
    {
        cout << "\nEnter City: ";
        cin >> city;

        cout << "Temperature (C): ";
        cin >> temperature;

        cout << "Humidity (%): ";
        cin >> humidity;

        cout << "Wind Speed (km/h): ";
        cin >> windSpeed;
    }

    void display() override
    {
        cout << "\n--- Current Weather ---\n";
        cout << "City: " << city << endl;
        cout << "Temperature: " << temperature << " C\n";
        cout << "Humidity: " << humidity << "%\n";
        cout << "Wind Speed: " << windSpeed << " km/h\n";
    }

    string getData() override
    {
        return "CURRENT | " + city +
               " | Temp=" + to_string(temperature) +
               " | Humidity=" + to_string(humidity) +
               " | Wind=" + to_string(windSpeed);
    }
};

//================ FORECAST WEATHER =================

class ForecastWeather : public WeatherData
{
private:
    int forecastDays;
    float predictedRainfall;

public:
    void input() override
    {
        cout << "\nEnter City: ";
        cin >> city;

        cout << "Predicted Temperature (C): ";
        cin >> temperature;

        cout << "Forecast Days: ";
        cin >> forecastDays;

        cout << "Predicted Rainfall (mm): ";
        cin >> predictedRainfall;
    }

    void display() override
    {
        cout << "\n--- Forecast Weather ---\n";
        cout << "City: " << city << endl;
        cout << "Temperature: " << temperature << " C\n";
        cout << "Forecast Days: " << forecastDays << endl;
        cout << "Rainfall: " << predictedRainfall << " mm\n";
    }

    string getData() override
    {
        return "FORECAST | " + city +
               " | Temp=" + to_string(temperature) +
               " | Days=" + to_string(forecastDays) +
               " | Rainfall=" + to_string(predictedRainfall);
    }
};

//================ FILE MANAGER =================

class FileManager
{
public:
    void save(string data)
    {
        ofstream file("weather.txt", ios::app);

        if(file)
        {
            file << data << endl;
            cout << "\nData Saved Successfully!\n";
        }
        else
        {
            cout << "\nFile Error!\n";
        }

        file.close();
    }

    void showFile()
    {
        ifstream file("weather.txt");

        if(!file)
        {
            cout << "\nNo Records Found!\n";
            return;
        }

        string line;

        cout << "\n===== SAVED RECORDS =====\n";

        while(getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }
};

//================ WEATHER STATION =================

class WeatherStation
{
private:
    FileManager fm;

public:

    // Static Polymorphism
    void search(string city)
    {
        cout << "\nSearching weather records of "
             << city << endl;
    }

    void search(string city, string date)
    {
        cout << "\nSearching weather records of "
             << city
             << " on "
             << date << endl;
    }

    void menu()
    {
        int choice;

        do
        {
            cout << "\n==============================";
            cout << "\n     WEATHER STATION";
            cout << "\n==============================";
            cout << "\n1. Add Current Weather";
            cout << "\n2. Add Forecast Weather";
            cout << "\n3. View Saved Records";
            cout << "\n4. Search By City";
            cout << "\n5. Search By City & Date";
            cout << "\n0. Exit";

            cout << "\nEnter Choice: ";
            cin >> choice;

            switch(choice)
            {
                case 1:
                {
                    WeatherData* ptr;

                    ptr = new CurrentWeather();

                    ptr->input();
                    ptr->display();

                    fm.save(ptr->getData());

                    delete ptr;
                    break;
                }

                case 2:
                {
                    WeatherData* ptr;

                    ptr = new ForecastWeather();

                    ptr->input();
                    ptr->display();

                    fm.save(ptr->getData());

                    delete ptr;
                    break;
                }

                case 3:
                {
                    fm.showFile();
                    break;
                }

                case 4:
                {
                    string city;

                    cout << "Enter City: ";
                    cin >> city;

                    search(city);

                    break;
                }

                case 5:
                {
                    string city;
                    string date;

                    cout << "Enter City: ";
                    cin >> city;

                    cout << "Enter Date: ";
                    cin >> date;

                    search(city, date);

                    break;
                }

                case 0:
                {
                    cout << "\nThank You!\n";
                    break;
                }

                default:
                {
                    cout << "\nInvalid Choice!\n";
                }
            }

        } while(choice != 0);
    }
};

//================ MAIN =================

int main()
{
    WeatherStation ws;
    ws.menu();

    return 0;
}