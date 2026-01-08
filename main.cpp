#include <iostream.h>
#include <conio.h>
#include <fstream.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <dos.h>
#include <stdlib.h>
#include <time.h>

class Flight
{
public:
    char flightID[10];
    char flightName[20];
    char source[20];
    char destination[20];
    char date[15];
    char FlightTime[10];
    float price;
    int totalseats;

    Flight()
    {
        flightID[0] = '\0';
        flightName[0] = '\0';
        source[0] = '\0';
        destination[0] = '\0';
        date[0] = '\0';
        FlightTime[0] = '\0';
    }

    void inputdata();
    void displaydata();
    char *getFlightID();
    char *getFlightName();
};

void Flight::inputdata()
{
    int valid = 0;
    // Flight ID validation
    while (!valid)
    {
        cout << "\nEnter Flight ID (Max 7 chars, A-Z, 0-9): ";
        cin >> flightID;
        valid = 1;
        if (strlen(flightID) > 7)
        {
            cout << "\nFlight ID must not be more than 7 characters...";
            valid = 0;
            continue;
        }
        for (int i = 0; i < strlen(flightID); i++)
        {
            if (!isalnum(flightID[i]) || islower(flightID[i]))
            {
                cout << "\nFlight ID Must Only Contain Capital Letters...";
                valid = 0;
                break;
            }
        }
    }
    cin.ignore();

    // Flight Name validation (only alphabetic characters)
    valid = 0;
    while (!valid)
    {
        cout << "\nEnter Flight Name (only letters): ";
        cin.getline(flightName, 20);
        valid = 1;
        for (int i = 0; i < strlen(flightName); i++)
        {
            if (!isalpha(flightName[i]) && flightName[i] != ' ')
            {
                cout << "\nFlight Name Must Contain Only Characters....";
                valid = 0;
                break;
            }
        }
    }

    // Source validation (only alphabetic characters)
    valid = 0;
    while (!valid)
    {
        cout << "\nEnter Source (only letters): ";
        cin.getline(source, 20);
        valid = 1;
        for (int i = 0; i < strlen(source); i++)
        {
            if (!isalpha(source[i]) && source[i] != ' ')
            {
                cout << "\nSource Must Contain Only Characters...";
                valid = 0;
                break;
            }
        }
    }

    // Destination validation (only alphabetic characters)
    valid = 0;
    while (!valid)
    {
        cout << "\nEnter Destination (only letters): ";
        cin.getline(destination, 20);
        valid = 1;
        for (int i = 0; i < strlen(destination); i++)
        {
            if (!isalpha(destination[i]) && destination[i] != ' ')
            {
                cout << "\nDestination Must Contain Only Characters...";
                valid = 0;
                break;
            }
        }
    }

    // Date validation
    valid = 0;
    int day, month, year;
    time_t now = time(0);
    struct tm *current = localtime(&now);
    int currentYear = current->tm_year + 1900;
    int currentMonth = current->tm_mon + 1;
    int currentDay = current->tm_mday;
    int currentHour = current->tm_hour;
    int currentMinute = current->tm_min;

    while (!valid)
    {
        cout << "\nEnter Date (DD/MM/YYYY): ";
        cin >> date;
        if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3)
        {
            cout << "\nInvalid date format! Should Be DD/MM/YYYY";
            continue;
        }
        if (month > 12 || month < 1)
        {
            cout << "\nMonth must be between 1 and 12!";
            continue;
        }
        if (month == 2 && day > 28)
        {
            cout << "\nFebruary cannot have more than 28 days!";
            continue;
        }
        if (day < 1 || day > 31)
        {
            cout << "\nDay must be between 1 and 31!";
            continue;
        }
        if (year < currentYear ||
            (year == currentYear && month < currentMonth) ||
            (year == currentYear && month == currentMonth && day < currentDay))
        {
            cout << "\nDate must be in future!";
            continue;
        }
        valid = 1;
    }

    // Time validation
    valid = 0;
    int hour, minute;
    char ampm[3];
    cin.ignore();
    while (!valid)
    {
        cout << "\nEnter Time (HH:MM AM/PM): ";
        cin.getline(FlightTime, 20);
        if (sscanf(FlightTime, "%d:%d %s", &hour, &minute, ampm) != 3)
        {
            cout << "\nInvalid time format! Should Be HH:MM AM/PM";
            continue;
        }
        if (hour < 1 || hour > 12 || minute < 0 || minute > 59)
        {
            cout << "\nInvalid time! Hours (1-12), Minutes (0-59)";
            continue;
        }
        if (strcmp(ampm, "AM") != 0 && strcmp(ampm, "PM") != 0)
        {
            cout << "\nInvalid AM/PM specifier!";
            continue;
        }
        // Convert to 24-hour format for comparison
        int hour24 = hour;
        if (strcmp(ampm, "PM") == 0 && hour != 12)
            hour24 += 12;
        if (strcmp(ampm, "AM") == 0 && hour == 12)
            hour24 = 0;

        if (year == currentYear && month == currentMonth && day == currentDay)
        {
            if (hour24 < currentHour || (hour24 == currentHour && minute <= currentMinute))
            {
                cout << "\nTime must be in future from today!";
                continue;
            }
        }
        valid = 1;
    }

    // Price validation
    int validprice = 0;
    do
    {
        cout << "\nEnter Ticket Price (INR): ";
        cin >> price;
        if (price > 0)
        {
            validprice = 1;
        }
        else
        {
            cout << "\nPrice Must Be Greater Than 0...";
        }
    } while (!validprice);

    // Seats validation
    int validseats = 0;
    do
    {
        cout << "\nEnter Total Seats: ";
        cin >> totalseats;
        if (totalseats > 0)
        {
            validseats = 1;
        }
        else
        {
            cout << "\nSeats Must Be Greater Than 0...";
        }
    } while (!validseats);
}

void Flight::displaydata()
{
    cout << "\n    FlightID: " << flightID
         << "\n    FlightName: " << flightName
         << "\n    Source: " << source
         << "\n    Destination: " << destination
         << "\n    Date: " << date
         << "\n    Time: " << FlightTime
         << "\n    Price: " << price
         << "\n    Seats: " << totalseats;
    cout << "\n________________________";
    cout << "\n";
    delay(1500);
}

char *Flight::getFlightID()
{
    return flightID;
}

char *Flight::getFlightName()
{
    return flightName;
}

class Booking
{
public:
    char flightID[10];
    char phone[15];
    char paymentMethod[20];
    char flightName[20];
    char date[10];
    char time[10];
    int noofseats;
    float totalPrice;
};

class Admin
{
    char Adminname[20];
    char Adminpassword[20];

public:
    void login();
    void adminmenu();
    void addFlight();
    void displayFlights();
    void deleteFlight();
    void updateFlight();
    void searchFlightbyID();
    void generateReports();
    void viewALLBookings();
    void DownloadReport();
};

void Admin::login()
{
    ofstream fout("AdminLogin.txt");
    fout << "Naetik" << endl;
    fout << "Naetik@123";
    fout.close();

    char correctusername[20];
    char correctpassword[20];

    clrscr();
    cout << "\n";
    cout << "\t<><><><><><><><><> WELCOME TO ADMIN PORTAL <><><><><><><><><>";
    cout << "\n\nENTER ADMIN NAME: ";
    cin >> Adminname;
    cout << "\nENTER PASSWORD: ";
    char ch;
    int i = 0;
    while (1)
    {
        ch = getch();
        if (ch == 13)
        {
            Adminpassword[i] = '\0';
            break;
        }
        else if (ch == 8 && i > 0)
        {
            cout << "\b \b";
            i--;
        }
        else if (i < 19)
        {
            Adminpassword[i++] = ch;
            cout << "*";
        }
    }

    ifstream fin("AdminLogin.txt");
    fin.getline(correctusername, 20);
    fin.getline(correctpassword, 20);
    fin.close();

    if (strcmp(Adminname, correctusername) == 0 && strcmp(Adminpassword, correctpassword) == 0)
    {
        clrscr();
        adminmenu();
    }
    else
    {
        cout << "\n\nInvalid Username Or Password !!!";
        getch();
    }
}

void Admin::adminmenu()
{
    int choice;
    do
    {
        clrscr();
        cout << "\n";
        cout << "\t\t<<<<<<<<<<< WELCOME TO ADMIN MENU >>>>>>>>>>>>";
        cout << "\n";
        cout << "\n1. ADD FLIGHTS ";
        cout << "\n2. DISPLAY FLIGHTS ";
        cout << "\n3. DELETE FLIGHTS ";
        cout << "\n4. UPDATE FLIGHTS ";
        cout << "\n5. SEARCH FLIGHT ";
        cout << "\n6. GENERATE REPORTS";
        cout << "\n7. DOWNLOAD REPORT";
        cout << "\n8. LOG OUT ";
        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addFlight();
            break;
        case 2:
            displayFlights();
            break;
        case 3:
            deleteFlight();
            break;
        case 4:
            updateFlight();
            break;
        case 5:
            searchFlightbyID();
            break;
        case 6:
            generateReports();
            break;
        case 7:
            DownloadReport();
            break;
        case 8:
            cout << "\nEXITING ADMIN PORTAL...";
            cout << "\n";
            break;
        default:
            cout << "\n\nInvalid Choice!";
        }
        if (choice != 8)
        {
            cout << "\n\n\nPress any key to continue...";
            getch();
        }
    } while (choice != 8);
}

void Admin::addFlight()
{
    Flight f;
    f.inputdata();

    ofstream fout("FlightData.dat", ios::binary | ios::app);
    if (!fout)
    {
        cout << "\n\nError opening file!";
        return;
    }
    fout.write((char *)&f, sizeof(f));
    fout.close();

    clrscr();
    cout << "\n\nFlight Added Successfully!";
}

void Admin::displayFlights()
{
    clrscr();
    ifstream fin("FlightData.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError opening file!";
        return;
    }
    Flight f;
    int count = 0;

    while (fin.read((char *)&f, sizeof(f)))
    {
        f.displaydata();
        count++;
    }
    fin.close();
    if (count == 0)
    {
        cout << "\n\nNo Flights Available!";
    }
}

void Admin::deleteFlight()
{
    char deleteID[10];
    int found = 0;

    cout << "\n\nEnter Flight ID to Delete: ";
    cin >> deleteID;

    ifstream fin("FlightData.dat", ios::binary);
    ofstream temp("Temp.dat", ios::binary);
    if (!fin || !temp)
    {
        cout << "\nError opening file!";
        return;
    }

    Flight f;
    while (fin.read((char *)&f, sizeof(f)))
    {
        if (strcmp(deleteID, f.getFlightID()) == 0)
        {
            found = 1;
            clrscr();
            cout << "\n\nFlight found and Deleted Successfully";
        }
        else
        {
            temp.write((char *)&f, sizeof(f));
        }
    }
    fin.close();
    temp.close();

    remove("FlightData.dat");
    rename("Temp.dat", "FlightData.dat");

    if (!found)
    {
        cout << "\nFlight ID not Found!!";
    }
}

void Admin::updateFlight()
{
    char updateID[10];
    int flag = 0;

    cout << "\nEnter Flight ID to Update: ";
    cin >> updateID;

    ifstream fin("FlightData.dat", ios::binary);
    ofstream temp("Temp.dat", ios::binary);
    if (!fin || !temp)
    {
        cout << "\nError opening file!";
        return;
    }
    Flight f;
    while (fin.read((char *)&f, sizeof(f)))
    {
        if (strcmp(updateID, f.getFlightID()) == 0)
        {
            flag = 1;
            cout << "\nFlight Found, Enter New Details:\n";
            f.inputdata();
        }
        temp.write((char *)&f, sizeof(f));
    }
    fin.close();
    temp.close();

    remove("FlightData.dat");
    rename("Temp.dat", "FlightData.dat");

    if (flag)
    {
        cout << "\nFlight Updated Successfully!";
        getch();
    }
    else
    {
        cout << "\nFlight ID not Found!";
        getch();
    }
}

void Admin::searchFlightbyID()
{
    char searchID[20];
    int flag = 0;
    cout << "\nEnter Flight ID to Search: ";
    cin >> searchID;

    ifstream fin("FlightData.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError opening file!";
        return;
    }

    Flight f;
    while (fin.read((char *)&f, sizeof(f)))
    {
        if (strcmp(searchID, f.getFlightID()) == 0)
        {
            cout << "\nFlight Found: \n";
            f.displaydata();
            flag = 1;
            break;
        }
    }
    fin.close();
    if (!flag)
    {
        cout << "\nFlight ID not Found!";
        delay(1000);
    }
}

void Admin::generateReports()
{
    int option;
    clrscr();
    cout << "\n1. View All Flights";
    cout << "\n2. View All Bookings";
    cout << "\nEnter Your Choice: ";
    cin >> option;

    switch (option)
    {
    case 1:
        clrscr();
        displayFlights();
        break;
    case 2:
        clrscr();
        viewALLBookings();
        break;
    default:
        cout << "\nInvalid Option!!";
    }
}

void Admin::viewALLBookings()
{
    ifstream fin("booking.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError Opening Booking File!";
        return;
    }
    Booking b;
    int count = 0;

    cout << "\n<><><><><><> ALL BOOKINGS <><><><><><><>";
    while (fin.read((char *)&b, sizeof(b)))
    {
        cout << "\nBooking " << ++count << ":";
        cout << "\nFlight ID      : " << b.flightID;
        cout << "\nPhone Number   : " << b.phone;
        cout << "\nPayment Method : " << b.paymentMethod;
        cout << "\nSeats Booked   : " << b.noofseats;
        cout << "\nTotal Amount   : " << b.totalPrice;
        cout << "\n-------------------------------";
        delay(1000);
    }
    fin.close();

    if (count == 0)
    {
        cout << "\nNo bookings found!";
    }
}

void Admin::DownloadReport()
{
    clrscr();
    Booking b;
    Flight f;
    int count = 0;
    ifstream fin("booking.dat", ios::binary);
    ofstream outfile("Flights_report.txt");
    if (!fin || !outfile)
    {
        cout << "\nError Opening File for Report!";
        return;
    }
    cout << "\n**** FLIGHT REPORTS ***";
    while (fin.read((char *)&b, sizeof(b)))
    {
        cout << "\nBooking " << ++count << ":";
        cout << "\nFlight ID      : " << b.flightID;
        cout << "\nPhone Number   : " << b.phone;
        cout << "\nPayment Method : " << b.paymentMethod;
        cout << "\nSeats Booked   : " << b.noofseats;
        cout << "\nTotal Amount   : " << b.totalPrice;
        cout << "\n\n-------------------------------";
        delay(1500);
        outfile << "\nBooking " << count << ":";
        outfile << "\nFlight ID      : " << b.flightID;
        outfile << "\nPhone Number   : " << b.phone;
        outfile << "\nPayment Method : " << b.paymentMethod;
        outfile << "\nSeats Booked   : " << b.noofseats;
        outfile << "\nTotal Amount   : " << b.totalPrice;
        outfile << "\n\n---------------------------------";
    }
    fin.close();
    outfile.close();

    cout << "\nReport Generated and Saved as Flight_report.txt";
    return;
}

class User
{
    char username[20];
    char userpassword[20];

public:
    void login();
    void usermenu();
    void displayFlights();
    void searchFlightbyID();
    int bookFlight();
    void cancelFlight();
    void ViewBookingReport();
    void DownloadReport();
};

void User::login()
{
    ofstream fout("UserLogin.txt");
    fout << "Naetik" << endl;
    fout << "Naetik@123";
    fout.close();

    char correctusername[20];
    char correctpassword[20];

    clrscr();
    cout << "\n";
    cout << "\t<><><><><><><><><> WELCOME TO USER PORTAL <><><><><><><><><><>";
    cout << "\n";
    cout << "\nENTER USERNAME: ";
    cin >> username;
    cout << "\nENTER PASSWORD: ";
    char ch;
    int i = 0;
    while (1)
    {
        ch = getch();
        if (ch == 13)
        {
            userpassword[i] = '\0';
            break;
        }
        else if (ch == 8 && i > 0)
        {
            cout << "\b \b";
            i--;
        }
        else if (i < 19)
        {
            userpassword[i++] = ch;
            cout << "*";
        }
    }

    ifstream fin("UserLogin.txt");
    fin.getline(correctusername, 20);
    fin.getline(correctpassword, 20);
    fin.close();

    if (strcmp(username, correctusername) == 0 && strcmp(userpassword, correctpassword) == 0)
    {
        clrscr();
        usermenu();
    }
    else
    {
        cout << "\n\nInvalid Username Or Password !!!";
        getch();
    }
}

void User::usermenu()
{
    int choice;
    do
    {
        clrscr();
        cout << "\n";
        cout << "\t<><><><><><><><><> WELCOME TO USER MENU <><><><><><><><><><>";
        cout << "\n";
        cout << "\n1. DISPLAY FLIGHTS ";
        cout << "\n2. SEARCH FLIGHT ";
        cout << "\n3. BOOK FLIGHT ";
        cout << "\n4. CANCEL FLIGHT ";
        cout << "\n5. VIEW AND DOWNLOAD REPORT ";
        cout << "\n6. LOG OUT ";
        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            displayFlights();
            break;
        case 2:
            searchFlightbyID();
            break;
        case 3:
            bookFlight();
            break;
        case 4:
            cancelFlight();
            break;
        case 5:
            DownloadReport();
            break;
        case 6:
            cout << "\n";
            cout << "EXITING USER PORTAL...";
            break;
        default:
            cout << "\nInvalid Choice!";
        }
        if (choice != 6)
        {
            cout << "\n\nPress any key to continue...";
            getch();
        }
    } while (choice != 6);
}

void User::displayFlights()
{
    clrscr();
    ifstream fin("FlightData.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError opening file!";
        return;
    }
    Flight f;
    int count = 0;

    while (fin.read((char *)&f, sizeof(f)))
    {
        f.displaydata();
        count++;
    }
    fin.close();
    if (count == 0)
    {
        cout << "\nNo Flights Available!";
    }
}

void User::searchFlightbyID()
{
    char searchID[20];
    int flag = 0;
    cout << "\nEnter Flight ID to Search: ";
    cin >> searchID;

    ifstream fin("FlightData.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError opening file!";
        return;
    }

    Flight f;
    while (fin.read((char *)&f, sizeof(f)))
    {
        if (strcmp(searchID, f.getFlightID()) == 0)
        {
            cout << "\nFlight Found:";
            f.displaydata();
            flag = 1;
            break;
        }
    }
    fin.close();
    if (!flag)
    {
        cout << "\nFlight ID not Found!";
    }
}

int User::bookFlight()
{
    Flight f;
    char FlightName[10];
    char bookID[10];
    char seatsInput[10];
    char phone[15];
    char paymentMethod[20];
    int found = 0;

    clrscr();
    ifstream fin("FlightData.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError opening file!";
        return 0;
    }

    cout << "\nAvailable Flights:\n";
    int count = 0;
    while (fin.read((char *)&f, sizeof(f)))
    {
        if (count > 0)
            cout << "\n";
        f.displaydata();
        count++;
    }
    fin.close();
    if (count == 0)
    {
        cout << "\nNo Flights Available!";
        return 0;
    }

    cout << "\nEnter Flight ID to Book: ";
    cin >> bookID;

    cout << "\nEnter Number Of Seats You Want To Book: ";
    cin >> seatsInput;
    int noofseats = atoi(seatsInput);
    fin.open("FlightData.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError opening file!";
        return 0;
    }

    while (fin.read((char *)&f, sizeof(f)))
    {
        if (strcmp(f.getFlightID(), bookID) == 0)
        {
            if (f.totalseats > 0)
            {
                int validPhone = 0;
                do
                {
                    cout << "\nPlease Enter Your Phone Number (exactly 10 digits): ";
                    cin >> phone;
                    if (strlen(phone) == 10)
                    {
                        validPhone = 1;
                        for (int i = 0; i < 10; i++)
                        {
                            if (!isdigit(phone[i]))
                            {
                                validPhone = 0;
                                break;
                            }
                        }
                        if (!validPhone)
                        {
                            cout << "\nInvalid phone number! Please enter exactly 10 digits.";
                        }
                    }
                    else
                    {
                        cout << "\nPhone number must be exactly 10 digits!";
                    }
                } while (!validPhone);

                cout << "\nEnter Payment Method (e.g., CreditCard/UPI/NetBanking): ";
                cin.ignore();
                cin.getline(paymentMethod, 20);
                cout << "\n";
                cout << "\nPayment Successful !!!!!!..Thank you for Visiting";

                Booking b;
                strcpy(b.flightID, bookID);
                strcpy(b.flightName, f.getFlightName());
                strcpy(b.phone, phone);
                strcpy(b.paymentMethod, paymentMethod);
                b.noofseats = noofseats;
                b.totalPrice = noofseats * f.price;

                ofstream fout("booking.dat", ios::binary | ios::app);
                if (!fout)
                {
                    cout << "\nError opening booking file!";
                    return 0;
                }
                fout.write((char *)&b, sizeof(b));
                fout.close();

                f.totalseats -= noofseats;
                ofstream temp("Temp.dat", ios::binary);
                ifstream fin2("FlightData.dat", ios::binary);
                Flight f2;
                while (fin2.read((char *)&f2, sizeof(f2)))
                {
                    if (strcmp(f2.getFlightID(), bookID) == 0)
                    {
                        temp.write((char *)&f, sizeof(f));
                    }
                    else
                    {
                        temp.write((char *)&f2, sizeof(f2));
                    }
                }
                fin2.close();
                temp.close();
                remove("FlightData.dat");
                rename("Temp.dat", "FlightData.dat");

                cout << "\nFlight Booked Successfully!\n";
                f.displaydata();
                found = 1;
            }
            else
            {
                cout << "\nNo seats available!";
            }
            break;
        }
    }
    fin.close();

    if (!found)
    {
        cout << "\nFlight not available.";
    }
    return found;
}

void User::cancelFlight()
{
    char flightID[10];
    char phone[15];
    int found = 0;

    cout << "\nEnter Flight ID: ";
    cin >> flightID;
    int validPhone = 0;
    do
    {
        cout << "\nEnter Your Phone Number (exactly 10 digits): ";
        cin >> phone;
        if (strlen(phone) == 10)
        {
            validPhone = 1;
            for (int i = 0; i < 10; i++)
            {
                if (!isdigit(phone[i]))
                {
                    validPhone = 0;
                    break;
                }
            }
            if (!validPhone)
            {
                cout << "\nInvalid phone number! Please enter exactly 10 digits.";
            }
        }
        else
        {
            cout << "\nPhone number must be exactly 10 digits!";
        }
    } while (!validPhone);

    ifstream inFile("booking.dat", ios::binary);
    ofstream tempFile("temp.dat", ios::binary);

    if (!inFile || !tempFile)
    {
        cout << "\nError opening file!";
        return;
    }

    Booking b;
    while (inFile.read((char *)&b, sizeof(b)))
    {
        if (strcmp(b.flightID, flightID) == 0 && strcmp(b.phone, phone) == 0)
        {
            found = 1;
            fstream flightFile("FlightData.dat", ios::binary | ios::in | ios::out);
            Flight f;
            while (flightFile.read((char *)&f, sizeof(f)))
            {
                if (strcmp(f.flightID, flightID) == 0)
                {
                    f.totalseats += b.noofseats;
                    int pos = flightFile.tellg() - sizeof(f);
                    flightFile.seekp(pos);
                    flightFile.write((char *)&f, sizeof(f));

                    cout << "\nBooking cancelled successfully!\n";
                    cout << "\nUpdated Flight Details:\n";
                    f.displaydata();
                    break;
                }
            }
            flightFile.close();
        }
        else
        {
            tempFile.write((char *)&b, sizeof(b));
        }
    }

    inFile.close();
    tempFile.close();

    remove("bookings.dat");
    rename("temp.dat", "bookings.dat");

    if (!found)
    {
        cout << "\nBooking not found!\n";
    }
}

void User::DownloadReport()
{
    clrscr();
    char phone[15];
    int validPhone = 0;
    do
    {
        cout << "\nEnter Your Registered Phone Number (exactly 10 digits): ";
        cin >> phone;
        if (strlen(phone) == 10)
        {
            validPhone = 1;
            for (int i = 0; i < 10; i++)
            {
                if (!isdigit(phone[i]))
                {
                    validPhone = 0;
                    break;
                }
            }
            if (!validPhone)
            {
                cout << "\nInvalid phone number! Please enter exactly 10 digits.";
            }
        }
        else
        {
            cout << "\nPhone number must be exactly 10 digits!";
        }
    } while (!validPhone);

    ifstream fin("booking.dat", ios::binary);
    if (!fin)
    {
        cout << "\nError Opening Booking File!";
        return;
    }
    Booking b;
    int found = 0;
    ofstream out;

    cout << "\n**** ALL BOOKINGS ****";
    while (fin.read((char *)&b, sizeof(b)))
    {
        if (strcmp(b.phone, phone) == 0)
        {
            found = 1;
            cout << "\nFlight ID        : " << b.flightID;
            cout << "\nFlight Name      : " << b.flightName;
            cout << "\nPhone Number     : " << b.phone;
            cout << "\nPayment Method   : " << b.paymentMethod;
            cout << "\nSeats Booked     : " << b.noofseats;
            cout << "\nTotal Amount     : " << b.totalPrice;
            cout << "\n-------------------------------";
            delay(1000);
        }
    }
    fin.close();
    if (found == 0)
    {
        cout << "\nNo Booking Found For This Phone Number...";
        return;
    }
    char choice;
    cout << "\n\nDo You Want To Download This Report? (Y/N): ";
    cin >> choice;
    if (choice == 'Y' || choice == 'y')
    {
        fin.open("booking.dat", ios::binary);
        out.open("User_report.txt");

        while (fin.read((char *)&b, sizeof(b)))
        {
            if (strcmp(b.phone, phone) == 0)
            {
                out << "\nFlight ID        : " << b.flightID;
                out << "\nFlight Name      : " << b.flightName;
                out << "\nPhone Number     : " << b.phone;
                out << "\nPayment Method   : " << b.paymentMethod;
                out << "\n-------------------------------";
            }
        }
        fin.close();
        out.close();
        cout << "\nReport Generated And Saved As User_report.txt !!!";
    }
}

void main()
{
    clrscr();
    int choice;
    do
    {
        cout << "\t\t******************\n";
        cout << "\t\t***** FLIGHT SCHEDULING SYSTEM *****\n";
        cout << "\t\t******************\n";
        cout << "\n1. ADMIN LOGIN";
        cout << "\n2. USER LOGIN";
        cout << "\n3. EXIT";
        cout << "\n\nEnter Your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            Admin a;
            a.login();
            break;
        }
        case 2:
        {
            User u;
            u.login();
            break;
        }
        case 3:
            cout << "\nExiting System...";
            break;
        default:
            cout << "\nInvalid Choice!";
        }
        if (choice != 3)
        {
            cout << "\nPress any key to continue...";
            getch();
            clrscr();
        }
    } while (choice != 3);
}