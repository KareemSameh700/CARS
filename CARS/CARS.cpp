// CARS.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <fstream> //save and load data
using namespace std;
struct cars {
    string Brand;
    string Model;
    string Type;
    double price_day;
    int ID;
    int plate_number;
    bool availability;
};
struct customors {
    string Name[10];
    int ID[10];
    string phone[10];
    int license_number[10];
    int completed_rentals[10];
};
struct Rental {
    string start_day;
    string planned_day;
    string actual_return_day;
    double late_fee;
    double total_cost;
    int rental_ID;
    int customor_ID;
    int car_ID;
};
struct agent {
    string name;
    string password;
    int ID;
};

int main()
{
    static vector <cars> Allcars;
    static vector<Rental> Allrentals;

    // Load the rental data from the file and store it in the Allrentals vector
    ifstream rentalReadfile("rentals.txt");

    Rental temprental;

    while (getline(rentalReadfile, temprental.start_day))
    {
        getline(rentalReadfile, temprental.planned_day);
        getline(rentalReadfile, temprental.actual_return_day);

        rentalReadfile >> temprental.late_fee;
        rentalReadfile >> temprental.total_cost;
        rentalReadfile >> temprental.rental_ID;
        rentalReadfile >> temprental.customor_ID;
        rentalReadfile >> temprental.car_ID;

        rentalReadfile.ignore();

        Allrentals.push_back(temprental);
    }

    rentalReadfile.close();
    // Display the loaded rental data

    ifstream Carsreadfile("cars.txt");

    cars tempcar;

    // Read the car data from the file and store it in the Allcars vector
    while (getline(Carsreadfile, tempcar.Brand)) // Read the car brand as a string
    {
        getline(Carsreadfile, tempcar.Model);// Read the car model as a string
        getline(Carsreadfile, tempcar.Type);// Read the car type as a string

        Carsreadfile >> tempcar.ID; // Read the car ID as an integer
        Carsreadfile >> tempcar.price_day; // Read the price per day as a double
        Carsreadfile >> tempcar.plate_number; // Read the plate number as an integer

        string status;
        Carsreadfile >> status;// Read the availability status as a string

        tempcar.availability = (status == "Available"); // Convert string to boolean

        Carsreadfile.ignore();

        Allcars.push_back(tempcar);
    }

    Carsreadfile.close();
    // Display the loaded car data
    agent employee;


    employee.ID = 12345678;
    employee.name = "Ahmed12311";
    employee.password = "ahmed@ahmed";

    string username;
    string password;
    int id;

    cout << "Welcome!" << endl << "log in to continue" << endl;

    cout << "Enter the user name" << endl;
    getline(cin, username);

    cout << "Enter the Your ID" << endl;
    cin >> id;
    cin.ignore();

    cout << "Enter the Password" << endl;
    getline(cin, password);

    if (username == employee.name && password == employee.password && id == employee.ID)
    {
        cout << "Welcome again" << endl;

        int crowser;

        cout << "To add a new car press 1" << endl;
        cin >> crowser;
        cin.ignore();

        if (crowser == 1)
        {
            ofstream file("cars.txt", ios::app); // Create a file to save the car data -- ios::app is used to append data to the file instead of overwriting it
            cars addcar;

            cout << "Enter the Brand of the car" << endl;
            getline(cin, addcar.Brand);
            file << addcar.Brand << endl;

            cout << "Enter the Model of the car" << endl;
            getline(cin, addcar.Model);
            file << addcar.Model << endl;

            cout << "Enter the Type of the car" << endl;
            getline(cin, addcar.Type);
            file << addcar.Type << endl;

            cout << "Enter the ID of the car" << endl;
            cin >> addcar.ID;
            file << addcar.ID << endl;

            cout << "Enter the Price per day for the car" << endl;
            cin >> addcar.price_day;
            file << addcar.price_day << endl;

            cout << "Enter the Plate number of the car" << endl;
            cin >> addcar.plate_number;
            file << addcar.plate_number << endl;

            cout << "Is the car available now? Press 1 if available & 0 if not." << endl;
            cin >> addcar.availability;

            if (addcar.availability == 0)
                file << "Not available" << endl;

            else
                file << "Available" << endl;

            file.close(); // Close the file after writing the car data

            Allcars.push_back(addcar);

            cout << "Car added successfully!" << endl;
        }

        customors newcustomor;

        ifstream customerreadfile("customers.txt"); // Open the file to read the customer data

        customors oldcustomers; // Create a struct to hold the old customer data

        int i = 0;

        while (i < 10 && getline(customerreadfile, oldcustomers.Name[i]))
        {
            customerreadfile >> oldcustomers.ID[i];
            customerreadfile >> oldcustomers.license_number[i];
            customerreadfile.ignore();

            getline(customerreadfile, oldcustomers.phone[i]);

            customerreadfile >> oldcustomers.completed_rentals[i];
            customerreadfile.ignore();

            i++;
        }
        customerreadfile.close();

        for (int j = 0; j < i; j++)
        {
            cout << oldcustomers.Name[j] << " "
                << oldcustomers.ID[j] << endl;
        }
        ofstream file("customers.txt", ios::app); // Create a file to save the customer data -- ios::app is used to append data to the file instead of overwriting it
        for (int i = 0; i < 10; i++)
        {

            cout << "Enter the Name of the customor" << endl;

            getline(cin, newcustomor.Name[i]);
            file << newcustomor.Name[i] << endl;

            cout << "Enter the ID of the customor" << endl;
            cin >> newcustomor.ID[i];
            file << newcustomor.ID[i] << endl;

            cout << "Enter the License number of the customor" << endl;
            cin >> newcustomor.license_number[i];
            file << newcustomor.license_number[i] << endl;

            cin.ignore(); // Clear the input buffer before reading the phone number

            cout << "Enter the Phone number of the customor" << endl;
            getline(cin, newcustomor.phone[i]);
            file << newcustomor.phone[i] << endl;

            cout << "Enter the Completed rentals of the customor" << endl;
            cin >> newcustomor.completed_rentals[i];
            file << newcustomor.completed_rentals[i] << endl;


            cout << "Do you want to add another customor? Press 1 for yes and 0 for no." << endl;
            int choice;
            cin >> choice;
            cin.ignore();

            if (choice == 0)
                break;
            else
                continue;
        }
        file.close(); // Close the file after writing the customer data

        int rentalChoice;

        cout << "Do you want to create a new rental? Press 1 for yes and 0 for no." << endl;
        cin >> rentalChoice;
        cin.ignore();

        if (rentalChoice == 1)
        {
            if (rentalChoice == 1)
            {
                int customerID;
                cout << "Enter the Customer ID:" << endl;
                cin >> customerID;

                bool customerFound = false;

                for (int j = 0; j < i; j++)
                {
                    if (oldcustomers.ID[j] == customerID)
                    {
                        customerFound = true;
                        cout << "Customer found: " << oldcustomers.Name[j] << endl;
                        break;
                    }
                }

                if (!customerFound)
                {
                    cout << "Customer not found!" << endl;
                }
            }
        }

    }

    else
    {
        cout << "Wrong Data";
    }

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
