     
#include <iostream>
#include <string>
using namespace std;

// These arrays track everything the customer has put in their order so far.
// orderCount keeps track of how many different items are currently stored.
int orderCount = 0;
string orderCats[100];
string orderItems[100];
int orderPrices[100];
int orderQuantities[100];

// Menu lists and matching prices for each food category.
// Trailing spaces keep the columns lined up nicely when printed.
string Pasta[7] = {
    "Alfredo                 ",
    "Penne Arrabbiata        ",
    "Spaghetti Bolognese     ",
    "Mac & Cheese            ",
    "Lasagna                 ",
    "Carbonara               ",
    "Shrimp                  "
};
int pastaprices[7] = {140, 120, 180, 150, 200, 190, 230};

string Pizza[6] = {
    "Margherita              ",
    "Pepperoni               ",
    "Chicken BBQ             ",
    "Chicken ranch           ",
    "Seafood                 ",
    "Vegetarian              "
};
int pizzaprices[6] = {145, 190, 200, 210, 250, 170};

string Burger[4] = {
    "Classic beef burger     ",
    "Classic chicken burger  ",
    "Cheese burger           ",
    "double beef burger      "
};
int burgerprices[4] = {150, 130, 170, 200};

string Appetizers[5] = {
    "French fries            ",
    "Cheese fries            ",
    "Onion rings             ",
    "Mozzarella sticks       ",
    "chicken nuggets         "
};
int appetizersprices[5] = {50, 80, 65, 100, 90};

string Drinks[4] = {
    "Cola                   ",
    "Fanta                  ",
    "Water                  ",
    "Juice                  "
};
int drinksprices[4] = {30, 25, 15, 20};

// Function declarations so main() can call them before their full code below.
void adder(string items[], int prices[], int size, string categoryName);
void finishOrder();
void editOrder();
void cancelOrder();

int main()
{
    // Welcome banner shown once when the program starts
    cout << "+-----------------------------------------------------------+" << endl;
    cout << "|                        BIT & BITE                         |" << endl;
    cout << "|                  YOUR FOOD ORDERING SYSTEM                |" << endl;
    cout << "+-----------------------------------------------------------+" << endl;
    cout << "                 **************************                  " << endl;
    cout << "                 * WELCOME TO BIT & BITE! *                  " << endl;
    cout << "                 **************************                  " << endl;

    int choice;

    // Keep showing the menu so the user can keep adding or finish when ready
    while (true)
    {
        cout << endl;
        cout << "+-----------------------------------------+" << endl;
        cout << "|                MAIN MENU                |" << endl;
        cout << "+-----------------------------------------+" << endl;
        cout << "|  1. Add item                            |" << endl;
        cout << "|  2. Edit order                          |" << endl;
        cout << "|  3. Cancel order                        |" << endl;
        cout << "|  4. Finish order                        |" << endl;
        cout << "|  5. Exit                                |" << endl;
        cout << "+-----------------------------------------+" << endl;
        cout << ">> Enter your choice: ";

        cin >> choice;

        if (choice == 1)
        {
            int category;
            cout << endl;
            cout << "+-----------------------------------------+" << endl;
            cout << "|            CHOOSE A CATEGORY            |" << endl;
            cout << "+-----------------------------------------+" << endl;
            cout << "|  1. Pasta                               |" << endl;
            cout << "|  2. Pizza                               |" << endl;
            cout << "|  3. Burger                              |" << endl;
            cout << "|  4. Appetizers                          |" << endl;
            cout << "|  5. Drinks                              |" << endl;
            cout << "+-----------------------------------------+" << endl;
            cout << ">> Category number: ";

            cin >> category;

            // Pass the chosen category's arrays and size into adder()
            if (category == 1)
            {
                adder(Pasta, pastaprices, 7, "Pasta");
            }
            else if (category == 2)
            {
                adder(Pizza, pizzaprices, 6, "Pizza");
            }
            else if (category == 3)
            {
                adder(Burger, burgerprices, 4, "Burger");
            }
            else if (category == 4)
            {
                adder(Appetizers, appetizersprices, 5, "Appetizers");
            }
            else if (category == 5)
            {
                adder(Drinks, drinksprices, 4, "Drinks");
            }
            else
            {
                cout << endl;
                cout << "[!] Invalid category! Please pick 1 to 5." << endl;
            }
        }

        if (choice == 2)
        {
            cout << endl;
            cout << "-------------------------------------------" << endl;
            cout << "               EDIT ORDER                  " << endl;
            cout << "-------------------------------------------" << endl;

            editOrder();
        }

        if (choice == 3)
        {
            cout << endl;
            cout << "-------------------------------------------" << endl;
            cout << "              CANCEL ORDER                 " << endl;
            cout << "-------------------------------------------" << endl;

            cancelOrder();
        }

        // Print the bill and wrap up the order
        if (choice == 4)
        {
            finishOrder();
        }

        // Exit the program when the customer chooses option 5
        else if (choice == 5)
        {
            cout << endl;
            cout << "Thank you for using BIT & BITE!" << endl;
            cout << "Goodbye!" << endl;
            break;
        }
    }

    return 0;
}

// Handles picking an item from any category, confirming quantity, and saving it
void adder(string items[], int prices[], int size, string categoryName)
{
    int item, quantity, confirmation;

    cout << endl;
    cout << "+---------------------------------------------------+" << endl;
    cout << "                 " << categoryName << " MENU" << endl;
    cout << "+---------------------------------------------------+" << endl;

    // Print all items in this category starting at number 1
    for (int i = 0; i < size; i++)
    {
        cout << "  " << i + 1 << ". " << items[i]
             << " | Price: " << prices[i] << " EGP" << endl;
    }
    cout << "+---------------------------------------------------+" << endl;
    cout << ">> Choose your item: ";
    cin >> item;

    // Make sure the user picked a valid item number
    if (item >= 1 && item <= size)
    {
        cout << "---------------------------------------------------" << endl;
        cout << "Selected item: " << items[item - 1] << endl;
        cout << "---------------------------------------------------" << endl;

        cout << ">> Enter quantity: ";
        cin >> quantity;

        // Reject zero or negative quantities early
        if (quantity <= 0)
        {
            cout << endl;
            cout << "[!] Invalid quantity! Quantity must be 1 or more." << endl;
            return;
        }

        // Start at -1 so the loop below runs at least once for a clear 1 or 0 answer
        confirmation = -1;

        cout << endl;
        cout << "---------------------------------------------------" << endl;
        cout << "Confirm adding " << quantity << " x " << items[item - 1] << "?" << endl;
        cout << "---------------------------------------------------" << endl;

        while (confirmation != 0 && confirmation != 1)
        {
            cout << ">> Enter 1 to confirm or 0 to cancel: ";
            cin >> confirmation;
        }

        if (confirmation == 1)
        {
            int found = 0;

            // If this exact item is already in the order, just add to its quantity
            for (int i = 0; i < orderCount; i++)
            {
                if (orderCats[i] == categoryName &&
                    orderItems[i] == items[item - 1])
                {
                    orderQuantities[i] += quantity;
                    found = 1;
                    break;
                }
            }

            // Otherwise, save it as a new row in the order arrays
            if (found == 0)
            {
                if (orderCount < 100)
                {
                    orderCats[orderCount] = categoryName;
                    orderItems[orderCount] = items[item - 1];
                    orderPrices[orderCount] = prices[item - 1];
                    orderQuantities[orderCount] = quantity;

                    orderCount++;

                    cout << endl;
                    cout << "[OK] Item added to your order successfully!" << endl;
                }
                else
                {
                    cout << endl;
                    cout << "[!] Order storage is full!" << endl;
                }
            }
            else
            {
                cout << endl;
                cout << "[OK] Quantity updated in your order!" << endl;
            }
        }
        else
        {
            cout << endl;
            cout << "[x] Item cancelled." << endl;
        }
    }
    else
    {
        cout << endl;
        cout << "[!] Invalid item number!" << endl;
    }
}

// Allows the customer to edit, replace, or delete an existing order item
void editOrder()
{
    // Check if there are any items in the order before editing
    if (orderCount == 0)
    {
        cout << endl;
        cout << "[!] Your order is currently empty!" << endl;
        return;
    }

    int selectedItem;

    // Display all current order items with their numbers
    cout << endl;
    cout << "+---------------------------------------------------+" << endl;
    cout << "                 CURRENT ORDER                      " << endl;
    cout << "+---------------------------------------------------+" << endl;

    // Loop through the order arrays to display all saved items
    for (int i = 0; i < orderCount; i++)
    {
        cout << "  " << i + 1 << ". "
             << orderItems[i]
             << " | Category: " << orderCats[i]
             << " | Price: " << orderPrices[i]
             << " EGP | Quantity: " << orderQuantities[i] << endl;
    }

    // Ask the customer to select which item they want to edit
    cout << "+---------------------------------------------------+" << endl;
    cout << ">> Select the item number you want to edit: ";
    cin >> selectedItem;

    // Validate the selected item number
    if (selectedItem < 1 || selectedItem > orderCount)
    {
        cout << endl;
        cout << "[!] Invalid item number!" << endl;
        return;
    }

    // Convert the customer's item number into an array index
    int index = selectedItem - 1;
    int operation;

    // Display the available editing operations
    cout << endl;
    cout << "+-------------------------------------------+" << endl;
    cout << "|              EDIT OPTIONS                 |" << endl;
    cout << "+-------------------------------------------+" << endl;
    cout << "|  1. Change quantity                       |" << endl;
    cout << "|  2. Replace item                          |" << endl;
    cout << "|  3. Delete item                           |" << endl;
    cout << "+-------------------------------------------+" << endl;
    cout << ">> Choose an operation: ";
    cin >> operation;

    // Change the quantity of the selected item
    if (operation == 1)
    {
        int newQuantity;

        // Ask for the new quantity
        cout << ">> Enter the new quantity: ";
        cin >> newQuantity;

        // Prevent the customer from entering zero or a negative quantity
        if (newQuantity <= 0)
        {
            cout << endl;
            cout << "[!] Invalid quantity! Quantity must be 1 or more." << endl;
            return;
        }

        // Update the quantity in the orderQuantities array
        orderQuantities[index] = newQuantity;

        cout << endl;
        cout << "[OK] Item quantity updated successfully!" << endl;
    }

    // Replace the selected item with another item
    else if (operation == 2)
    {
        int category;
        int item;

        // Display the available food categories
        cout << endl;
        cout << "+-----------------------------------------+" << endl;
        cout << "|            CHOOSE A CATEGORY            |" << endl;
        cout << "+-----------------------------------------+" << endl;
        cout << "|  1. Pasta                               |" << endl;
        cout << "|  2. Pizza                               |" << endl;
        cout << "|  3. Burger                              |" << endl;
        cout << "|  4. Appetizers                          |" << endl;
        cout << "|  5. Drinks                              |" << endl;
        cout << "+-----------------------------------------+" << endl;
        cout << ">> Category number: ";
        cin >> category;

        // Display the selected category menu and replace the item directly
        if (category == 1)
        {
            cout << endl;
            cout << "+---------------------------------------------------+" << endl;
            cout << "                 Pasta MENU" << endl;
            cout << "+---------------------------------------------------+" << endl;

            for (int i = 0; i < 7; i++)
            {
                cout << "  " << i + 1 << ". " << Pasta[i]
                     << " | Price: " << pastaprices[i] << " EGP" << endl;
            }

            cout << "+---------------------------------------------------+" << endl;
            cout << ">> Choose the new item: ";
            cin >> item;

            if (item < 1 || item > 7)
            {
                cout << endl;
                cout << "[!] Invalid item number!" << endl;
                return;
            }

            orderItems[index] = Pasta[item - 1];
            orderCats[index] = "Pasta";
            orderPrices[index] = pastaprices[item - 1];
        }
        else if (category == 2)
        {
            cout << endl;
            cout << "+---------------------------------------------------+" << endl;
            cout << "                 Pizza MENU" << endl;
            cout << "+---------------------------------------------------+" << endl;

            for (int i = 0; i < 6; i++)
            {
                cout << "  " << i + 1 << ". " << Pizza[i]
                     << " | Price: " << pizzaprices[i] << " EGP" << endl;
            }

            cout << "+---------------------------------------------------+" << endl;
            cout << ">> Choose the new item: ";
            cin >> item;

            if (item < 1 || item > 6)
            {
                cout << endl;
                cout << "[!] Invalid item number!" << endl;
                return;
            }

            orderItems[index] = Pizza[item - 1];
            orderCats[index] = "Pizza";
            orderPrices[index] = pizzaprices[item - 1];
        }
        else if (category == 3)
        {
            cout << endl;
            cout << "+---------------------------------------------------+" << endl;
            cout << "                 Burger MENU" << endl;
            cout << "+---------------------------------------------------+" << endl;

            for (int i = 0; i < 4; i++)
            {
                cout << "  " << i + 1 << ". " << Burger[i]
                     << " | Price: " << burgerprices[i] << " EGP" << endl;
            }

            cout << "+---------------------------------------------------+" << endl;
            cout << ">> Choose the new item: ";
            cin >> item;

            if (item < 1 || item > 4)
            {
                cout << endl;
                cout << "[!] Invalid item number!" << endl;
                return;
            }

            orderItems[index] = Burger[item - 1];
            orderCats[index] = "Burger";
            orderPrices[index] = burgerprices[item - 1];
        }
        else if (category == 4)
        {
            cout << endl;
            cout << "+---------------------------------------------------+" << endl;
            cout << "                 Appetizers MENU" << endl;
            cout << "+---------------------------------------------------+" << endl;

            for (int i = 0; i < 5; i++)
            {
                cout << "  " << i + 1 << ". " << Appetizers[i]
                     << " | Price: " << appetizersprices[i] << " EGP" << endl;
            }

            cout << "+---------------------------------------------------+" << endl;
            cout << ">> Choose the new item: ";
            cin >> item;

            if (item < 1 || item > 5)
            {
                cout << endl;
                cout << "[!] Invalid item number!" << endl;
                return;
            }

            orderItems[index] = Appetizers[item - 1];
            orderCats[index] = "Appetizers";
            orderPrices[index] = appetizersprices[item - 1];
        }
        else if (category == 5)
        {
            cout << endl;
            cout << "+---------------------------------------------------+" << endl;
            cout << "                 Drinks MENU" << endl;
            cout << "+---------------------------------------------------+" << endl;

            for (int i = 0; i < 4; i++)
            {
                cout << "  " << i + 1 << ". " << Drinks[i]
                     << " | Price: " << drinksprices[i] << " EGP" << endl;
            }

            cout << "+---------------------------------------------------+" << endl;
            cout << ">> Choose the new item: ";
            cin >> item;

            if (item < 1 || item > 4)
            {
                cout << endl;
                cout << "[!] Invalid item number!" << endl;
                return;
            }

            orderItems[index] = Drinks[item - 1];
            orderCats[index] = "Drinks";
            orderPrices[index] = drinksprices[item - 1];
        }
        else
        {
            cout << endl;
            cout << "[!] Invalid category!" << endl;
            return;
        }

        // The old quantity stays unchanged after replacing the item
        // Search for another row containing the same category, item, and price
        int foundIndex = -1;

        for (int i = 0; i < orderCount; i++)
        {
            if (i != index &&
                orderCats[i] == orderCats[index] &&
                orderItems[i] == orderItems[index] &&
                orderPrices[i] == orderPrices[index])
            {
                foundIndex = i;
                break;
            }
        }

        // If the new item already exists, merge the quantities
        if (foundIndex != -1)
        {
            orderQuantities[foundIndex] += orderQuantities[index];

            // Remove the edited row by shifting the remaining items left
            for (int i = index; i < orderCount - 1; i++)
            {
                orderCats[i] = orderCats[i + 1];
                orderItems[i] = orderItems[i + 1];
                orderPrices[i] = orderPrices[i + 1];
                orderQuantities[i] = orderQuantities[i + 1];
            }

            // Decrease the number of stored items after merging
            orderCount--;

            cout << endl;
            cout << "[OK] Item replaced and merged with the existing item!" << endl;
        }
        else
        {
            cout << endl;
            cout << "[OK] Item replaced successfully!" << endl;
        }
    }

    // Delete the selected item using temporary arrays
    else if (operation == 3)
    {
        // Create temporary arrays to store the remaining order items
        string newCats[100];
        string newItems[100];
        int newPrices[100];
        int newQuantities[100];

        int newCount = 0;

        // Copy all items except the selected one into temporary arrays
        for (int i = 0; i < orderCount; i++)
        {
            if (i != index)
            {
                newCats[newCount] = orderCats[i];
                newItems[newCount] = orderItems[i];
                newPrices[newCount] = orderPrices[i];
                newQuantities[newCount] = orderQuantities[i];

                newCount++;
            }
        }

        // Copy the remaining items back into the original order arrays
        for (int i = 0; i < newCount; i++)
        {
            orderCats[i] = newCats[i];
            orderItems[i] = newItems[i];
            orderPrices[i] = newPrices[i];
            orderQuantities[i] = newQuantities[i];
        }

        // Update the order counter after deletion
        orderCount = newCount;

        cout << endl;
        cout << "[OK] Item deleted successfully!" << endl;
    }

    // Handle invalid operation choices
    else
    {
        cout << endl;
        cout << "[!] Invalid operation!" << endl;
    }
}

// Prints the final receipt grouped by category, calculates 14% VAT, and confirms checkout
void finishOrder()
{
    if (orderCount == 0)
    {
        cout << endl;
        cout << "-------------------------------------------" << endl;
        cout << "[!] Your order is currently empty!" << endl;
        cout << "-------------------------------------------" << endl;
        return;
    }

    int orderType;
    double deliveryFee = 0;

    // Ask the customer whether the order is dine-in or delivery
    cout << endl;
    cout << "+-----------------------------------------+" << endl;
    cout << "|            CHOOSE ORDER TYPE            |" << endl;
    cout << "+-----------------------------------------+" << endl;
    cout << "|  1. Dine In                             |" << endl;
    cout << "|  2. Delivery                            |" << endl;
    cout << "+-----------------------------------------+" << endl;

    do
    {
        cout << ">> Choose 1 for Dine In or 2 for Delivery: ";
        cin >> orderType;

        if (orderType != 1 && orderType != 2)
        {
            cout << "[!] Invalid choice! Please choose 1 or 2." << endl;
        }

    } while (orderType != 1 && orderType != 2);

    // Add a delivery fee of 30 EGP if the customer chooses delivery
    if (orderType == 2)
    {
        deliveryFee = 30;
    }

    string categories[5] = {
        "Pasta",
        "Pizza",
        "Burger",
        "Appetizers",
        "Drinks"
    };

    double subtotal = 0;
    double vat;
    double total;

    cout << endl;
    cout << "+========================================================+" << endl;
    cout << "|                    BIT & BITE RECEIPT                  |" << endl;
    cout << "+========================================================+" << endl;

    // Loop through categories in order so the receipt stays organized
    for (int c = 0; c < 5; c++)
    {
        int categoryFound = 0;

        // Only print a category heading if at least one item from it was ordered
        for (int i = 0; i < orderCount; i++)
        {
            if (orderCats[i] == categories[c])
            {
                categoryFound = 1;
            }
        }

        if (categoryFound == 1)
        {
            cout << endl;
            cout << "  *** " << categories[c] << " ***" << endl;
            cout << "  ------------------------------------------------------" << endl;

            for (int i = 0; i < orderCount; i++)
            {
                if (orderCats[i] == categories[c])
                {
                    int itemTotal = orderPrices[i] * orderQuantities[i];

                    cout << "  " << orderItems[i]
                         << " x" << orderQuantities[i]
                         << " | " << orderPrices[i] << " EGP each"
                         << " | " << itemTotal << " EGP" << endl;

                    subtotal += itemTotal;
                }
            }
        }
    }

    // Calculate 14% VAT and add the delivery fee to the final total
    vat = subtotal * 0.14;
    total = subtotal + vat + deliveryFee;

    cout << endl;
    cout << "+========================================================+" << endl;
    cout << "  Subtotal:             " << subtotal << " EGP" << endl;
    cout << "  VAT (14%):            " << vat << " EGP" << endl;
    cout << "  Delivery Fee:         " << deliveryFee << " EGP" << endl;
    cout << "+--------------------------------------------------------+" << endl;
    cout << "  TOTAL DUE:            " << total << " EGP" << endl;
    cout << "+========================================================+" << endl;

    int confirmation;

    do
    {
        cout << ">> Confirm your order? (1 = Yes, 0 = No): ";
        cin >> confirmation;

    } while (confirmation != 0 && confirmation != 1);

    if (confirmation == 1)
    {
        cout << endl;
        cout << "+--------------------------------------------------------+" << endl;
        cout << "|  [OK] Your order has been placed successfully!         |" << endl;
        cout << "|  Thank you for choosing BIT & BITE!                    |" << endl;
        cout << "+--------------------------------------------------------+" << endl;

        // Reset the order counter so the next order starts fresh
        orderCount = 0;
    }
    else
    {
        cout << endl;
        cout << "+--------------------------------------------------------+" << endl;
        cout << "|  [x] Order confirmation cancelled.                     |" << endl;
        cout << "|  You can edit your order from the main menu.           |" << endl;
        cout << "+--------------------------------------------------------+" << endl;
    }
}

// Cancels the entire current order after customer confirmation
void cancelOrder()
{
    // Check whether the customer has any items to cancel
    if (orderCount == 0)
    {
        cout << endl;
        cout << "[!] Your order is currently empty!" << endl;
        return;
    }

    int confirmation;

    // Display all items currently saved in the order
    cout << endl;
    cout << "+---------------------------------------------------+" << endl;
    cout << "                 CURRENT ORDER                      " << endl;
    cout << "+---------------------------------------------------+" << endl;

    for (int i = 0; i < orderCount; i++)
    {
        cout << "  " << i + 1 << ". "
             << orderItems[i]
             << " | Category: " << orderCats[i]
             << " | Price: " << orderPrices[i]
             << " EGP | Quantity: " << orderQuantities[i] << endl;
    }

    cout << "+---------------------------------------------------+" << endl;
    cout << "[!] Are you sure you want to cancel the entire order?" << endl;

    // Ask the customer to confirm or reject the cancellation
    do
    {
        cout << ">> Enter 1 to confirm cancellation or 0 to go back: ";
        cin >> confirmation;

    } while (confirmation != 0 && confirmation != 1);

    if (confirmation == 1)
    {
        // Clear all saved order data from the arrays
        for (int i = 0; i < orderCount; i++)
        {
            orderCats[i] = "";
            orderItems[i] = "";
            orderPrices[i] = 0;
            orderQuantities[i] = 0;
        }

        // Reset the counter so the order starts empty
        orderCount = 0;

        cout << endl;
        cout << "+---------------------------------------------------+" << endl;
        cout << "|  [OK] Your order has been cancelled successfully. |" << endl;
        cout << "+---------------------------------------------------+" << endl;
    }
    else
    {
        cout << endl;
        cout << "[x] Order cancellation aborted." << endl;
        cout << "[OK] Your order is still saved." << endl;
    }
}
