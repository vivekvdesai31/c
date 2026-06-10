#ifndef INVOICE_H
#define INVOICE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define GST_RATE 0.18
#define MAX_NAME_LEN 100
#define MAX_ITEM_NAME_LEN 100
#define MAX_INVOICE_ITEMS 50

// Customer node structure for linked list
typedef struct Customer {
    int id;
    char name[MAX_NAME_LEN];
    struct Customer* next;
} Customer;

// Item node structure for linked list
typedef struct Item {
    int id;
    char name[MAX_ITEM_NAME_LEN];
    float price;
    struct Item* next;
} Item;

// Structure to hold selected items for invoice
typedef struct {
    int itemId;
    char itemName[MAX_ITEM_NAME_LEN];
    int quantity;
    float price;
} InvoiceItem;

// Function declarations

// Linked list operations
Customer* createCustomerNode(int id, const char* name);
Item* createItemNode(int id, const char* name, float price);
void freeCustomerList(Customer* head);
void freeItemList(Item* head);

// CSV file operations
Customer* loadCustomers(const char* filename);
Item* loadItems(const char* filename);
void saveCustomer(const char* filename, int id, const char* name);

// Customer operations
void displayCustomers(Customer* head);
int getNextCustomerId(Customer* head);
Customer* addNewCustomer(Customer* head, const char* filename);

// Item operations
void displayItems(Item* head);

// Invoice operations
void generateInvoice(Customer* customer, InvoiceItem* items, int itemCount);

#endif // INVOICE_H
