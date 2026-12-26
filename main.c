
#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>
using namespace std;

// ================= ADDRESS CLASS =================

class Address
{
public:
    string houseNo;
    string street;
    string city;
    string state;
    int pincode;
};

// ================= PRODUCT CLASS =================

class Product
{
public:
    string name;
    float price;
    int quantity;
};

// Forward declarations
class Bank;
class Shopping;

void billing(Shopping &shop, Bank &bank, const string &pass);

// ================= INPUT FUNCTIONS =================

int readInt(const string &message)
{
    int value;
    string line;

    while (true)
    {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra))
            return value;

        cout << "Invalid input. Enter an integer.\n";
    }
}

float readFloat(const string &message)
{
    float value;
    string line;

    while (true)
    {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra) && isfinite(value))
            return value;

        cout << "Invalid input. Enter a valid number.\n";
    }
}

string readText(const string &message)
{
    string value;

    while (true)
    {
        cout << message;
        getline(cin, value);

        if (!value.empty())
            return value;

        cout << "Input cannot be empty.\n";
    }
}

// ================= BANK CLASS =================

class Bank
{
private:
    int accountNo;
    float balance;
    string name;
    string password;
    Address address;
    string email;

    // Private password verification
    bool verifyPassword(const string &pass)
    {
        return password == pass;
    }

    bool authenticate()
    {
        string pass = readText("Enter bank password: ");

        if (verifyPassword(pass))
            return true;

        cout << "Incorrect password!\n";
        return false;
    }

    // Friend function
    friend void billing(
        Shopping &shop,
        Bank &bank,
        const string &pass
    );

public:

    // Constructor
    Bank(int acc, float bal, string customer,
         string pwd, Address addr, string mail)
    {
        accountNo = acc;
        balance = bal;
        name = customer;
        password = pwd;
        address = addr;
        email = mail;
    }

    // Bank menu
    void menu()
    {
        cout << "\n========== BANK MENU ==========\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Balance Enquiry\n";
        cout << "4. Proceed to Shopping\n";
        cout << "5. Exit\n";
        cout << "================================\n";
    }

    // Deposit
    void deposit(float amount)
    {
        if (!authenticate())
            return;

        if (amount <= 0 || !isfinite(amount) ||
            !isfinite(balance + amount))
        {
            cout << "Invalid deposit amount!\n";
            return;
        }

        balance += amount;

        cout << fixed << setprecision(2);
        cout << "Deposit successful!\n";
        cout << "Updated Balance: Rs. " << balance << "\n";
    }

    // Withdraw
    void withdraw(float amount)
    {
        if (!authenticate())
            return;

        if (amount <= 0 || !isfinite(amount))
        {
            cout << "Invalid withdrawal amount!\n";
            return;
        }

        if (amount > balance)
        {
            cout << "Insufficient bank balance!\n";
            return;
        }

        balance -= amount;

        cout << fixed << setprecision(2);
        cout << "Withdrawal successful!\n";
        cout << "Remaining Balance: Rs. " << balance << "\n";
    }

    // Balance enquiry
    void balEnq()
    {
        if (!authenticate())
            return;

        cout << fixed << setprecision(2);

        cout << "\nAccount Number: " << accountNo << "\n";
        cout << "Customer Name: " << name << "\n";
        cout << "Email: " << email << "\n";

        cout << "Address: "
             << address.houseNo << ", "
             << address.street << ", "
             << address.city << ", "
             << address.state << ", "
             << address.pincode << "\n";

        cout << "Current Balance: Rs. " << balance << "\n";
    }
};

// ================= SHOPPING CLASS =================

class Shopping
{
private:
    Product products[20];
    int totalItems;
    float totalAmount;

    // Calculate total amount
    void calculateTotal()
    {
        totalAmount = 0;

        for (int i = 0; i < totalItems; i++)
        {
            totalAmount +=
                products[i].price * products[i].quantity;
        }
    }

    // Friend function
    friend void billing(
        Shopping &shop,
        Bank &bank,
        const string &pass
    );

public:

    // Constructor
    Shopping()
    {
        totalItems = 0;
        totalAmount = 0;
    }

    // Shopping menu
    void menu()
    {
        cout << "\n========== SHOPPING MENU ==========\n";
        cout << "1. Add to Cart\n";
        cout << "2. View Cart\n";
        cout << "3. Delete Item / Reduce Quantity\n";
        cout << "4. Billing\n";
        cout << "5. Return to Bank Menu\n";
        cout << "===================================\n";
    }

    // Add product
    void addToCart()
    {
        if (totalItems >= 20)
        {
            cout << "Shopping cart is full!\n";
            return;
        }

        Product p;

        p.name = readText("Enter product name: ");
        p.price = readFloat("Enter product price: ");
        p.quantity = readInt("Enter quantity: ");

        if (p.price <= 0 || p.quantity <= 0)
        {
            cout << "Invalid product details!\n";
            return;
        }

        if (!isfinite(p.price * p.quantity) ||
            !isfinite(totalAmount + p.price * p.quantity))
        {
            cout << "Product total is too large!\n";
            return;
        }

        products[totalItems] = p;
        totalItems++;

        calculateTotal();

        cout << "Item added successfully!\n";
    }

    // View cart
    void viewCart()
    {
        if (totalItems == 0)
        {
            cout << "\nShopping cart is empty!\n";
            return;
        }

        cout << fixed << setprecision(2);

        cout << "\n=============== YOUR CART ===============\n";

        for (int i = 0; i < totalItems; i++)
        {
            float itemTotal =
                products[i].price * products[i].quantity;

            cout << i + 1 << ". "
                 << products[i].name
                 << " | Price: Rs. " << products[i].price
                 << " | Quantity: " << products[i].quantity
                 << " | Total: Rs. " << itemTotal << "\n";
        }

        cout << "------------------------------------------\n";
        cout << "Total Amount: Rs. " << totalAmount << "\n";
    }

    // Delete item or reduce quantity
    void deleteItem()
    {
        if (totalItems == 0)
        {
            cout << "Shopping cart is empty!\n";
            return;
        }

        string itemName =
            readText("Enter product name to delete/reduce: ");

        int index = -1;

        for (int i = 0; i < totalItems; i++)
        {
            if (products[i].name == itemName)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "Product not found!\n";
            return;
        }

        cout << "Available quantity: "
             << products[index].quantity << "\n";

        int qty = readInt("Enter quantity to remove: ");

        if (qty <= 0)
        {
            cout << "Invalid quantity!\n";
            return;
        }

        if (qty >= products[index].quantity)
        {
            // Remove complete product
            for (int i = index; i < totalItems - 1; i++)
            {
                products[i] = products[i + 1];
            }

            totalItems--;

            cout << "Product deleted successfully!\n";
        }
        else
        {
            // Reduce product quantity
            products[index].quantity -= qty;

            cout << "Product quantity reduced successfully!\n";
        }

        calculateTotal();
    }

    // Clear cart
    void clearCart()
    {
        totalItems = 0;
        totalAmount = 0;
    }
};

// ================= BILLING FRIEND FUNCTION =================

void billing(Shopping &shop, Bank &bank, const string &pass)
{
    cout << "\n========== BILLING ==========\n";

    if (shop.totalItems == 0)
    {
        cout << "Shopping cart is empty!\n";
        return;
    }

    cout << fixed << setprecision(2);

    cout << "Total Purchase Amount: Rs. "
         << shop.totalAmount << "\n";

    // Password verification
    if (!bank.verifyPassword(pass))
    {
        cout << "Incorrect password! Billing failed.\n";
        return;
    }

    // Check sufficient balance
    if (bank.balance < shop.totalAmount)
    {
        cout << "Insufficient bank balance!\n";
        cout << "Billing unsuccessful.\n";
        return;
    }

    // Deduct purchase amount
    bank.balance -= shop.totalAmount;

    cout << "\nBilling Successful!\n";

    cout << "Amount Deducted: Rs. "
         << shop.totalAmount << "\n";

    cout << "Remaining Bank Balance: Rs. "
         << bank.balance << "\n";

    // Clear cart after successful payment
    shop.clearCart();

    cout << "\nCart is now empty.\n";
}

// ================= MAIN FUNCTION =================

int main()
{
    cout << "========================================\n";
    cout << "   BANKING AND SHOPPING MANAGEMENT\n";
    cout << "========================================\n";

    cout << "\nCreate Customer Bank Account\n";

    int accountNo = readInt("Enter account number: ");

    string name = readText("Enter customer name: ");

    string password = readText("Create bank password: ");

    Address addr;

    addr.houseNo = readText("Enter house number: ");
    addr.street = readText("Enter street: ");
    addr.city = readText("Enter city: ");
    addr.state = readText("Enter state: ");
    addr.pincode = readInt("Enter pincode: ");

    string email = readText("Enter email: ");

    float initialBalance;

    do
    {
        initialBalance =
            readFloat("Enter initial bank balance: ");

        if (initialBalance < 0)
            cout << "Balance cannot be negative!\n";

    } while (initialBalance < 0);

    // Create Bank and Shopping objects
    Bank bank(accountNo, initialBalance,
              name, password, addr, email);

    Shopping shop;

    int choice;
    bool running = true;

    // Main bank menu
    while (running)
    {
        bank.menu();

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1:
            {
                float amount =
                    readFloat("Enter deposit amount: ");

                bank.deposit(amount);
                break;
            }

            case 2:
            {
                float amount =
                    readFloat("Enter withdrawal amount: ");

                bank.withdraw(amount);
                break;
            }

            case 3:
                bank.balEnq();
                break;

            case 4:
            {
                bool shopping = true;

                while (shopping)
                {
                    shop.menu();

                    int shopChoice =
                        readInt("Enter your choice: ");

                    switch (shopChoice)
                    {
                        case 1:
                            shop.addToCart();
                            break;

                        case 2:
                            shop.viewCart();
                            break;

                        case 3:
                            shop.deleteItem();
                            break;

                        case 4:
                        {
                            string pass =
                                readText("Enter bank password: ");

                            billing(shop, bank, pass);
                            break;
                        }

                        case 5:
                            shopping = false;
                            break;

                        default:
                            cout << "Invalid shopping choice!\n";
                    }
                }

                break;
            }

            case 5:
                cout << "\nThank you for using our system!\n";
                running = false;
                break;

            default:
                cout << "Invalid bank choice!\n";
        }
    }

    return 0;
}
