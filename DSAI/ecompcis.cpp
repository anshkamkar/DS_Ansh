#include <iostream>
#include <string>
#include <limits>
using namespace std;

class product {
    public:
    int id;
    string name;
    float price;
    int quantity;
    product* next;
    product* hashNext;
};

product* head = NULL;

const int table_size = 10;
product* hashTable[table_size] = { NULL };

int hashFunction(int id){
    return id % table_size;
}

void addProduct() {
    product* newProduct = new product();

    cout << "Enter Product ID: ";
    cin >> newProduct->id;

    // Check for duplicate ID
    int index = hashFunction(newProduct->id);
    product* temp = hashTable[index];

    while (temp != NULL) {
        if (temp->id == newProduct->id) {
            cout << "Product ID already exists. Addition failed." << endl;
            delete newProduct;
            return;
        }
        temp = temp->hashNext;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter product name: ";
    getline(cin, newProduct->name);

    cout << "Enter product price: ";
    cin >> newProduct->price;

    cout << "Enter product quantity: ";
    cin >> newProduct->quantity;

    // Add product to the linked list
    newProduct->next = head;
    head = newProduct;

    // Add product to the hash table
    newProduct->hashNext = hashTable[index];
    hashTable[index] = newProduct;

    cout << "Product added successfully." << endl;
}

void searchProduct()
{
    int id;

    cout << "Enter Product ID to search: ";
    cin >> id;

    int index = hashFunction(id);
    product* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "Product found:" << endl;
            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Price: " << temp->price << endl;
            cout << "Quantity: " << temp->quantity << endl;
            return;
        }

        temp = temp->hashNext;
    }

    cout << "Product with ID " << id << " not found." << endl;
}

void updateProduct()
{
    int id;

    cout << "Enter Product ID to update: ";
    cin >> id;

    int index = hashFunction(id);
    product* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter new product name: ";
            getline(cin, temp->name);

            cout << "Enter new product price: ";
            cin >> temp->price;

            cout << "Enter new product quantity: ";
            cin >> temp->quantity;

            cout << "Product updated successfully." << endl;
            return;
        }

        temp = temp->hashNext;
    }

    cout << "Product with ID " << id << " not found." << endl;
}

void displayProduct()
{
    product* temp = head;

    if (temp == NULL)
    {
        cout << "No product records available." << endl;
        return;
    }

    cout << "All Product Records:" << endl;

    while (temp != NULL)
    {
        cout << "ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Price: " << temp->price << endl;
        cout << "Quantity: " << temp->quantity << endl;
        cout << "-------------------" << endl;

        temp = temp->next;
    }
}

void deleteProduct()
{
    int id;

    cout << "Enter Product ID to delete: ";
    cin >> id;

    int index = hashFunction(id);

    // Delete product from hash table
    product* temp = hashTable[index];
    product* prev = NULL;

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            if (prev == NULL)
                hashTable[index] = temp->hashNext;
            else
                prev->hashNext = temp->hashNext;

            break;
        }

        prev = temp;
        temp = temp->hashNext;
    }

    if (temp == NULL)
    {
        cout << "Product with ID " << id << " not found." << endl;
        return;
    }

    // Delete product from linked list
    product* current = head;
    product* previous = NULL;

    while (current != NULL)
    {
        if (current->id == id)
        {
            if (previous == NULL)
                head = current->next;
            else
                previous->next = current->next;

            delete current;

            cout << "Product deleted successfully." << endl;
            return;
        }

        previous = current;
        current = current->next;
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\nProduct Inventory Management System" << endl;
        cout << "1. Add New Product" << endl;
        cout << "2. Search Product by ID" << endl;
        cout << "3. Display All Product Records" << endl;
        cout << "4. Update Product Details" << endl;
        cout << "5. Delete Product" << endl;
        cout << "6. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                searchProduct();
                break;

            case 3:
                displayProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                deleteProduct();
                break;

            case 6:
                cout << "Exiting the program." << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 6);

    return 0;
}