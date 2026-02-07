#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include <cmath>
#include <memory>
#include <fstream>   // <-- Added for file writing

using namespace std;

// Base Interface
class IInvoiceEntity {
public:
    virtual void displayInfo() const = 0;
    virtual string getInfoText() const = 0; // <-- Added for file output
    virtual ~IInvoiceEntity() {}
};

// Product Class
class Product : public IInvoiceEntity {
private:
    string name;
    float price;
    int quantity;

public:
    Product(string n = "Unknown", float p = 0.0f, int q = 0)
        : name(n), price(p), quantity(q) {}

    Product(const Product& other)
        : name(other.name), price(other.price), quantity(other.quantity) {}

    float calculateLineTotal() const {
        return price * quantity;
    }

    void displayInfo() const override {
        cout << "Product: " << name
            << ", Price: " << price
            << ", Qty: " << quantity;
    }

    string getInfoText() const override {
        stringstream ss;
        ss << left << setw(12) << name
           << setw(8) << price
           << setw(6) << quantity
           << setw(8) << calculateLineTotal();
        return ss.str();
    }

    string getName() const { return name; }
    float getPrice() const { return price; }
    int getQuantity() const { return quantity; }
};

// Customer Class
class Customer : public IInvoiceEntity {
protected:
    string name;
    string address;
    string phone;
    static const vector<string> specialMembers;

public:
    Customer(string n = "", string a = "", string p = "")
        : name(n), address(a), phone(p) {}

    void displayInfo() const override {
        cout << "Name: " << name
            << "\nAddress: " << address
            << "\nPhone: " << phone;
    }

    string getInfoText() const override {
        stringstream ss;
        ss << "Name: " << name
           << "\nAddress: " << address
           << "\nPhone: " << phone;
        return ss.str();
    }

    virtual float getMemberDiscountRate() const {
        return 0.0f;
    }

    bool isSpecial() const {
        for (const string& num : specialMembers) {
            if (phone == num) return true;
        }
        return false;
    }

    string getName() const { return name; }
};

const vector<string> Customer::specialMembers = {
    "01782662022", "01521710688", "01833678542",
    "01731736898", "01925193446"
};

// Special Customer Class
class SpecialCustomer : public Customer {
public:
    SpecialCustomer(string n, string a, string p)
        : Customer(n, a, p) {}

    float getMemberDiscountRate() const override {
        return 0.10f;
    }

    void displayInfo() const override {
        cout << "Name: " << name << " (Special Member)"
            << "\nAddress: " << address
            << "\nPhone: " << phone;
    }

    string getInfoText() const override {
        stringstream ss;
        ss << "Name: " << name << " (Special Member)"
           << "\nAddress: " << address
           << "\nPhone: " << phone;
        return ss.str();
    }
};

// Invoice Class
class Invoice : public IInvoiceEntity {
private:
    unique_ptr<Customer> customer;
    vector<Product> items;
    time_t invoiceTime;

public:
    Invoice(unique_ptr<Customer> cust, const vector<Product>& list)
        : customer(move(cust)), items(list), invoiceTime(time(nullptr)) {}

    float getSubtotal() const {
        float total = 0;
        for (const auto& p : items) total += p.calculateLineTotal();
        return total;
    }

    float getLoyaltyDiscount(float subtotal) const {
        int points = floor(subtotal / 10.0f);
        int group = points / 50;
        return subtotal * (group * 0.012f);
    }

    float getGrandTotal() const {
        float subtotal = getSubtotal();
        float memberDisc = subtotal * customer->getMemberDiscountRate();
        float loyaltyDisc = getLoyaltyDiscount(subtotal);
        float vat = subtotal * 0.05f;
        return subtotal - memberDisc - loyaltyDisc + vat;
    }

    // Build invoice text (for saving to file)
    string getInfoText() const override {
        stringstream ss;

        float subtotal = getSubtotal();
        float memberDisc = subtotal * customer->getMemberDiscountRate();
        float loyaltyDisc = getLoyaltyDiscount(subtotal);
        float vat = subtotal * 0.05f;
        float total = getGrandTotal();
        string date = ctime(&invoiceTime);

        ss << "*** WELCOME TO OUR STORE ***\n";
        ss << "Date & Time: " << date << "\n";

        ss << "Customer Information:\n";
        ss << customer->getInfoText() << "\n";

        ss << "Membership: "
           << (customer->getMemberDiscountRate() > 0 ? "10% Discount" : "None") << "\n\n";

        ss << "Product        Price   Qty   Total\n";
        ss << "-----------------------------------\n";

        for (const auto& p : items)
            ss << p.getInfoText() << "\n";

        ss << "-----------------------------------\n";
        ss << "Subtotal            : " << subtotal << "\n";
        if (memberDisc > 0) ss << "Member Discount     : -" << memberDisc << "\n";
        if (loyaltyDisc > 0) ss << "Loyalty Discount    : -" << loyaltyDisc << "\n";
        ss << "VAT (5%)            : " << vat << "\n";
        ss << "Grand Total         : " << total << "\n\n";

        ss << "Thank you for shopping with us!\n";

        return ss.str();
    }

    // Print to console
    void displayInfo() const override {
        cout << getInfoText();
    }

    // Save invoice into a txt file
    void saveToFile() const {
        ofstream file("invoice.txt");
        file << getInfoText();
        file.close();

        cout << "\nInvoice saved to invoice.txt successfully!\n";
    }
};

// Main Program
int main() {
    string name, address, phone;
    int numProducts;

    cout << "Enter Customer Name: ";
    getline(cin, name);
    cout << "Enter Address: ";
    getline(cin, address);
    cout << "Enter Phone: ";
    getline(cin, phone);

    cout << "\nNumber of products: ";
    cin >> numProducts;

    vector<Product> items;
    for (int i = 0; i < numProducts; i++) {
        cin.ignore();
        string pname;
        float pprice;
        int pqty;

        cout << "\nProduct " << i + 1 << " Name: ";
        getline(cin, pname);
        cout << "Price: ";
        cin >> pprice;
        cout << "Quantity: ";
        cin >> pqty;

        items.emplace_back(pname, pprice, pqty);
    }

    cin.ignore();
    cout << "\nPress Enter to generate invoice...";
    cin.get();

    system("cls");

    unique_ptr<Customer> cust;

    Customer temp(name, address, phone);
    if (temp.isSpecial())
        cust = make_unique<SpecialCustomer>(name, address, phone);
    else
        cust = make_unique<Customer>(name, address, phone);

    Invoice invoice(move(cust), items);

    // Print on screen
    invoice.displayInfo();

    // Save to TXT File
    invoice.saveToFile();

    return 0;
}
