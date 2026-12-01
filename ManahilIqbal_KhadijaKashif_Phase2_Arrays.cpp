#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Named constants for array sizes (only globals allowed)
const int NUM_DESTINATIONS = 4;
const int NUM_ACTIVITIES = 5;

// Function Prototypes
int displayMenu();

int linearSearch(const string arr[], int size, string key);

void viewDestinations(const string destinationNames[],
    const int accommodationRate[], const int transportRate[],
    const int foodRate[]);

void lookUpActivityCost(const string destinationNames[],
    const string activityNames[],
    const int activityCost[][NUM_ACTIVITIES]);

void getTripDetails(int&, int&, int&, int&, int&,
    string&, int&, int&,
    const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[],
    const string activityNames[],
    const int activityCost[][NUM_ACTIVITIES]);

int selectDestination(string&, int&, int&, int,
    const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRate[], int&);

int selectActivities(int, int, const string activityNames[],
    const int activityCost[][NUM_ACTIVITIES], bool selected[]);

int calculateTripCost(int, int, int, int, int, int,
    int&, int&);

void checkBudget(int, int);

void displayCostBreakdown(int, int, int, int, string, int);


// MENU DISPLAY FUNCTION
// Shows the four menu options and returns the user's choice.
int displayMenu()
{
    int choice;

    cout << "\n===== TRIP PLANNER =====" << endl;
    cout << "1. Plan a New Trip" << endl;
    cout << "2. View Available Destinations" << endl;
    cout << "3. Look Up Activity Cost" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    return choice;
}


// LINEAR SEARCH FUNCTION
// Searches a string array for an exact (case-sensitive) match.
// Returns the index of the match, or -1 if the key is not found.
int linearSearch(const string arr[], int size, string key)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
            return i;
    }
    return -1;
}


// MAIN FUNCTION
int main()
{
    // Destination data (parallel 1D arrays, same index = same destination)
    string destinationNames[NUM_DESTINATIONS] =
        { "Murree", "Hunza", "Swat", "Naran" };
    int accommodationRate[NUM_DESTINATIONS] = { 9000, 12000, 8000, 10000 };
    int transportRate[NUM_DESTINATIONS] = { 4000, 15000, 6000, 8000 };
    int foodRateArr[NUM_DESTINATIONS] = { 3000, 3000, 2000, 2500 };

    // Activity data
    string activityNames[NUM_ACTIVITIES] =
        { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };

    // 2D array: row = destination, column = activity
    int activityCostTable[NUM_DESTINATIONS][NUM_ACTIVITIES] =
    {
        { 500, 1000,  800, 300, 1500 },   // Murree
        { 700, 1200, 1500, 400, 2000 },   // Hunza
        { 400,  900, 1000, 350, 1800 },   // Swat
        { 600, 1500, 1200, 300, 2200 }    // Naran
    };

    int choice;
    int travellers, days, budget;

    int transportCost, activityCost, totaltripCost;
    int foodRate, foodCost;

    int accommodationCost, accommodationRateUsed;

    string destination;

    do
    {
        choice = displayMenu();

        if (choice == 1)
        {
            getTripDetails(travellers, days, budget,
                transportCost, activityCost,
                destination, foodRate, accommodationRateUsed,
                destinationNames, accommodationRate,
                transportRate, foodRateArr,
                activityNames, activityCostTable);

            totaltripCost = calculateTripCost(
                travellers, days,
                accommodationRateUsed, foodRate,
                transportCost, activityCost,
                accommodationCost, foodCost);

            checkBudget(totaltripCost, budget);

            displayCostBreakdown(accommodationCost,
                transportCost, activityCost,
                totaltripCost, destination, foodCost);
        }
        else if (choice == 2)
        {
            viewDestinations(destinationNames, accommodationRate,
                transportRate, foodRateArr);
        }
        else if (choice == 3)
        {
            lookUpActivityCost(destinationNames, activityNames,
                activityCostTable);
        }
        else if (choice == 4)
        {
            cout << "Thank you for visiting! Goodbye!" << endl;
        }
        else
        {
            cout << "Invalid Choice!" << endl;
        }

    } while (choice != 4);

    return 0;
}


// FUNCTION TO VIEW ALL DESTINATIONS
// Loops through the parallel arrays and prints each destination's rates.
void viewDestinations(const string destinationNames[],
    const int accommodationRate[], const int transportRate[],
    const int foodRate[])
{
    cout << "\n AVAILABLE DESTINATIONS " << endl;
    cout << "No.      Name          Accomodation     Transport    Food " << endl;

    for (int i = 0; i < NUM_DESTINATIONS; i++)
    {
        cout <<i+1<< "           " 
            <<destinationNames[i] << "        "
         << accommodationRate[i] <<"     "
         << transportRate[i] << "       "
         << foodRate[i] << endl;
    }
    cout << "(Accommodation: PKR per room per night, Transport: PKR per person"
        << " return, Food: PKR per person per day)" << endl;
}


// FUNCTION TO LOOK UP THE COST OF AN ACTIVITY AT A DESTINATION
// Asks for both names first, then uses linear search on each.
// Prints the cost from the 2D array if both are found.
void lookUpActivityCost(const string destinationNames[],
    const string activityNames[],
    const int activityCost[][NUM_ACTIVITIES])
{
    string destName, actName;

    cout << "\nEnter destination name: ";
    cin >> destName;
    cout << "Enter activity name: ";
    cin >> actName;

    int destIndex = linearSearch(destinationNames, NUM_DESTINATIONS, destName);
    int actIndex = linearSearch(activityNames, NUM_ACTIVITIES, actName);

    if (destIndex == -1)
        cout << "Destination not found" << endl;
    if (actIndex == -1)
        cout << "Activity not found" << endl;

    if (destIndex != -1 && actIndex != -1)
    {
        cout << "Cost of " << actName << " in " << destName << ": PKR "
            << activityCost[destIndex][actIndex] << " per person" << endl;
    }
}


// FUNCTION TO GET TRIP DETAILS
// Validates travellers, days and budget, then selects destination
// and activities using the arrays passed in.
void getTripDetails(int& travellers, int& days, int& budget,
    int& transportCost, int& activityCost,
    string& destination, int& foodRate,
    int& accommodationRateUsed,
    const string destinationNames[], const int accommodationRate[],
    const int transportRate[], const int foodRateArr[],
    const string activityNames[],
    const int activityCostTable[][NUM_ACTIVITIES])
{
    int destIndex;
    bool selected[NUM_ACTIVITIES];

    do
    {
        cout << "\nEnter number of travellers (1-10): ";
        cin >> travellers;

        if (travellers < 1 || travellers > 10)
            cout << "Invalid number of travellers!" << endl;

    } while (travellers < 1 || travellers > 10);


    do
    {
        cout << "Enter number of days (1-30): ";
        cin >> days;

        if (days < 1 || days > 30)
            cout << "Invalid days!" << endl;

    } while (days < 1 || days > 30);


    do
    {
        cout << "Enter budget (PKR): ";
        cin >> budget;

        if (budget <= 0)
            cout << "Invalid budget!" << endl;

    } while (budget <= 0);


    transportCost = selectDestination(
        destination, foodRate, accommodationRateUsed, travellers,
        destinationNames, accommodationRate, transportRate,
        foodRateArr, destIndex);

    // Reset selection flags for this trip
    for (int j = 0; j < NUM_ACTIVITIES; j++)
        selected[j] = false;

    activityCost = selectActivities(travellers, destIndex, activityNames,
        activityCostTable, selected);
}


// FUNCTION TO SELECT DESTINATION
// Lists destinations from the array, reads a valid choice, copies that
// destination's rates from the parallel arrays and returns transport cost.
int selectDestination(string& destination,
    int& foodRate, int& accommodationRate, int travellers,
    const string destinationNames[], const int accommodationRateArr[],
    const int transportRateArr[], const int foodRateArr[],
    int& destIndex)
{
    int choice;

    cout << "\n DESTINATIONS " << endl;
    for (int i = 0; i < NUM_DESTINATIONS; i++)
        cout << (i + 1) << ". " << destinationNames[i] << endl;

    do
    {
        cout << "Enter destination choice: ";
        cin >> choice;

        if (choice < 1 || choice > NUM_DESTINATIONS)
            cout << "Invalid choice!" << endl;

    } while (choice < 1 || choice > NUM_DESTINATIONS);

    destIndex = choice - 1;
    destination = destinationNames[destIndex];
    accommodationRate = accommodationRateArr[destIndex];
    foodRate = foodRateArr[destIndex];

    return transportRateArr[destIndex] * travellers;
}


// FUNCTION TO SELECT ACTIVITIES
// Shows activity prices for the chosen destination (2D array row),
// records choices in selected[] (duplicates rejected), and returns
// travellers x sum of selected activity costs.
int selectActivities(int travellers, int destIndex,
    const string activityNames[],
    const int activityCostTable[][NUM_ACTIVITIES], bool selected[])
{
    int choice;
    int total = 0;

    cout << "\n ACTIVITIES " << endl;
    for (int j = 0; j < NUM_ACTIVITIES; j++)
        cout << (j + 1) << ". " << activityNames[j] << " - Rs. "
        << activityCostTable[destIndex][j] << endl;
    cout << "0. Finish" << endl;

    do
    {
        cout << "Enter activity choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= NUM_ACTIVITIES)
        {
            if (!selected[choice - 1])
            {
                selected[choice - 1] = true;
                cout << activityNames[choice - 1]
                    << " selected successfully!" << endl;
            }
            else
                cout << activityNames[choice - 1]
                << " is already added!" << endl;
        }
        else if (choice == 0)
        {
            cout << "Activities selection completed!" << endl;
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    // Sum the cost of every selected activity using a loop
    for (int j = 0; j < NUM_ACTIVITIES; j++)
    {
        if (selected[j])
            total += activityCostTable[destIndex][j];
    }

    return total * travellers;
}


// FUNCTION TO CALCULATE TOTAL TRIP COST
// Calculates accommodation and food cost, returns the overall total.
int calculateTripCost(int travellers, int days,
    int accommodationRate, int foodRate,
    int transportCost, int activityCost,
    int& accommodationCost, int& foodCost)
{
    int nights = days - 1;

    int rooms = (travellers + 1) / 2;

    accommodationCost = rooms * nights * accommodationRate;

    foodCost = travellers * days * foodRate;

    return accommodationCost + foodCost +
        transportCost + activityCost;
}


// FUNCTION TO CHECK BUDGET
// Prints whether the trip is within budget and the remaining/exceeding amount.
void checkBudget(int totaltripCost, int budget)
{
    int remaining, exceeding;

    if (totaltripCost <= budget)
    {
        remaining = budget - totaltripCost;

        cout << "\nBudget Status: WITHIN BUDGET" << endl;
        cout << "Remaining amount: Rs. " << remaining << endl;
    }
    else
    {
        exceeding = totaltripCost - budget;

        cout << "\nBudget Status: OVER BUDGET" << endl;
        cout << "Exceeding amount: Rs. " << exceeding << endl;
    }
}


// FUNCTION TO DISPLAY COST BREAKDOWN
// Prints the destination and every cost component of the trip.
void displayCostBreakdown(int accommodationCost,
    int transportCost, int activityCost,
    int totaltripCost, string destination, int foodCost)
{
    cout << "\n===== COST BREAKDOWN =====" << endl;

    cout << "Selected Destination: " << destination << endl;
    cout << "Accommodation Cost: Rs. " << accommodationCost << endl;
    cout << "Transport Cost: Rs. " << transportCost << endl;
    cout << "Activity Cost: Rs. " << activityCost << endl;
    cout << "Food Cost: Rs. " << foodCost << endl;
    cout << "Total Trip Cost: Rs. " << totaltripCost << endl;
}