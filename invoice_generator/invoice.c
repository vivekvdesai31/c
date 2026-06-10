#include "invoice.h"

/*=============================================================================
 * LINKED LIST OPERATIONS
 *===========================================================================*/

// Create a new customer node
Customer* createCustomerNode(int id, const char* name) {
    Customer* newNode = (Customer*)malloc(sizeof(Customer));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->id = id;
    strncpy(newNode->name, name, MAX_NAME_LEN - 1);
    newNode->name[MAX_NAME_LEN - 1] = '\0';
    newNode->next = NULL;
    return newNode;
}

// Create a new item node
Item* createItemNode(int id, const char* name, float price) {
    Item* newNode = (Item*)malloc(sizeof(Item));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->id = id;
    strncpy(newNode->name, name, MAX_ITEM_NAME_LEN - 1);
    newNode->name[MAX_ITEM_NAME_LEN - 1] = '\0';
    newNode->price = price;
    newNode->next = NULL;
    return newNode;
}

// Free customer linked list
void freeCustomerList(Customer* head) {
    Customer* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Free item linked list
void freeItemList(Item* head) {
    Item* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/*=============================================================================
 * CSV FILE OPERATIONS
 *===========================================================================*/

// Load customers from CSV file into linked list
Customer* loadCustomers(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Cannot open %s\n", filename);
        return NULL;
    }

    Customer* head = NULL;
    Customer* tail = NULL;
    char line[256];
    
    // Skip header line
    fgets(line, sizeof(line), file);
    
    // Read customer data
    while (fgets(line, sizeof(line), file)) {
        int id;
        char name[MAX_NAME_LEN];
        
        // Remove newline
        line[strcspn(line, "\r\n")] = 0;
        
        // Parse CSV line
        if (sscanf(line, "%d,%99[^\n]", &id, name) == 2) {
            Customer* newNode = createCustomerNode(id, name);
            
            if (head == NULL) {
                head = newNode;
                tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
    }
    
    fclose(file);
    return head;
}

// Load items from CSV file into linked list
Item* loadItems(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Cannot open %s\n", filename);
        return NULL;
    }

    Item* head = NULL;
    Item* tail = NULL;
    char line[256];
    
    // Skip header line
    fgets(line, sizeof(line), file);
    
    // Read item data
    while (fgets(line, sizeof(line), file)) {
        int id;
        char name[MAX_ITEM_NAME_LEN];
        float price;
        
        // Remove newline
        line[strcspn(line, "\r\n")] = 0;
        
        // Parse CSV line
        if (sscanf(line, "%d,%99[^,],%f", &id, name, &price) == 3) {
            Item* newNode = createItemNode(id, name, price);
            
            if (head == NULL) {
                head = newNode;
                tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
    }
    
    fclose(file);
    return head;
}

// Save a new customer to CSV file
void saveCustomer(const char* filename, int id, const char* name) {
    FILE* file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error: Cannot open %s\n", filename);
        return;
    }
    
    fprintf(file, "%d,%s\n", id, name);
    fclose(file);
}

/*=============================================================================
 * CUSTOMER OPERATIONS
 *===========================================================================*/

// Display all customers
void displayCustomers(Customer* head) {
    printf("\n========== EXISTING CUSTOMERS ==========\n");
    Customer* current = head;
    
    if (current == NULL) {
        printf("No customers found.\n");
        return;
    }
    
    while (current != NULL) {
        printf("ID: %d | Name: %s\n", current->id, current->name);
        current = current->next;
    }
    printf("========================================\n");
}

// Get the next customer ID (last ID + 1)
int getNextCustomerId(Customer* head) {
    if (head == NULL) return 1;
    
    Customer* current = head;
    int maxId = 0;
    
    while (current != NULL) {
        if (current->id > maxId) {
            maxId = current->id;
        }
        current = current->next;
    }
    
    return maxId + 1;
}

// Add a new customer
Customer* addNewCustomer(Customer* head, const char* filename) {
    int newId = getNextCustomerId(head);
    char name[MAX_NAME_LEN];
    
    printf("\n--- Add New Customer ---\n");
    printf("Customer ID: %d (auto-assigned)\n", newId);
    printf("Enter customer name: ");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0;  // Remove newline
    
    // Create new customer node
    Customer* newNode = createCustomerNode(newId, name);
    
    // Add to linked list
    if (head == NULL) {
        head = newNode;
    } else {
        Customer* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    
    // Save to CSV file
    saveCustomer(filename, newId, name);
    printf("Customer added successfully!\n");
    
    return head;
}

/*=============================================================================
 * ITEM OPERATIONS
 *===========================================================================*/

// Display all items with prices
void displayItems(Item* head) {
    printf("\n========== AVAILABLE ITEMS ==========\n");
    Item* current = head;
    
    while (current != NULL) {
        printf("ID: %d | %-20s | Price: %.2f\n", 
               current->id, current->name, current->price);
        current = current->next;
    }
    printf("=====================================\n");
}

/*=============================================================================
 * INVOICE OPERATIONS
 *===========================================================================*/

// Generate and print invoice
void generateInvoice(Customer* customer, InvoiceItem* items, int itemCount) {
    float subtotal = 0.0;
    
    printf("\n");
    printf("=====================================================\n");
    printf("                   INVOICE                           \n");
    printf("=====================================================\n");
    printf("Customer ID  : %d\n", customer->id);
    printf("Customer Name: %s\n", customer->name);
    printf("=====================================================\n");
    printf("%-20s %8s %10s %12s\n", "Item", "Qty", "Price", "Amount");
    printf("-----------------------------------------------------\n");
    
    // Print each item and calculate subtotal
    for (int i = 0; i < itemCount; i++) {
        float amount = items[i].price * items[i].quantity;
        printf("%-20s %8d %10.2f %12.2f\n", 
               items[i].itemName, items[i].quantity, 
               items[i].price, amount);
        subtotal += amount;
    }
    
    // Calculate GST and total
    float gstAmount = subtotal * GST_RATE;
    float grandTotal = subtotal + gstAmount;
    
    printf("-----------------------------------------------------\n");
    printf("%-41s %12.2f\n", "Subtotal:", subtotal);
    printf("%-41s %12.2f\n", "GST (18%):", gstAmount);
    printf("=====================================================\n");
    printf("%-41s %12.2f\n", "GRAND TOTAL:", grandTotal);
    printf("=====================================================\n");
}

/*=============================================================================
 * MAIN PROGRAM
 *===========================================================================*/

int main() {
    // File paths
    const char* customersFile = "customers.csv";
    const char* itemsFile = "items.csv";
    
    // Load data from CSV files
    Customer* customerList = loadCustomers(customersFile);
    Item* itemList = loadItems(itemsFile);
    
    if (itemList == NULL) {
        printf("Error: Failed to load items. Exiting.\n");
        freeCustomerList(customerList);
        return 1;
    }
    
    // Customer selection
    int choice;
    Customer* selectedCustomer = NULL;
    
    printf("\n======= INVOICE GENERATOR =======\n");
    printf("1. Select existing customer\n");
    printf("2. Add new customer\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar();  // Clear newline
    
    if (choice == 1) {
        // Select existing customer
        displayCustomers(customerList);
        int customerId;
        printf("\nEnter customer ID: ");
        scanf("%d", &customerId);
        getchar();  // Clear newline
        
        // Find customer in linked list
        Customer* current = customerList;
        while (current != NULL) {
            if (current->id == customerId) {
                selectedCustomer = current;
                break;
            }
            current = current->next;
        }
        
        if (selectedCustomer == NULL) {
            printf("Customer not found!\n");
            freeCustomerList(customerList);
            freeItemList(itemList);
            return 1;
        }
    } else if (choice == 2) {
        // Add new customer
        customerList = addNewCustomer(customerList, customersFile);
        
        // Get the newly added customer (last in list)
        Customer* current = customerList;
        while (current->next != NULL) {
            current = current->next;
        }
        selectedCustomer = current;
    } else {
        printf("Invalid choice!\n");
        freeCustomerList(customerList);
        freeItemList(itemList);
        return 1;
    }
    
    // Item selection for invoice
    InvoiceItem invoiceItems[MAX_INVOICE_ITEMS];
    int invoiceItemCount = 0;
    
    printf("\n--- Select Items for Invoice ---\n");
    displayItems(itemList);
    
    while (1) {
        int itemId, quantity;
        printf("\nEnter item ID (0 to finish): ");
        scanf("%d", &itemId);
        
        if (itemId == 0) break;
        
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        
        // Find item in linked list
        Item* current = itemList;
        while (current != NULL) {
            if (current->id == itemId) {
                invoiceItems[invoiceItemCount].itemId = itemId;
                strncpy(invoiceItems[invoiceItemCount].itemName, 
                        current->name, MAX_ITEM_NAME_LEN - 1);
                invoiceItems[invoiceItemCount].quantity = quantity;
                invoiceItems[invoiceItemCount].price = current->price;
                invoiceItemCount++;
                printf("Added: %s x %d\n", current->name, quantity);
                break;
            }
            current = current->next;
        }
        
        if (current == NULL) {
            printf("Item not found!\n");
        }
    }
    
    // Generate and print invoice
    if (invoiceItemCount > 0) {
        generateInvoice(selectedCustomer, invoiceItems, invoiceItemCount);
    } else {
        printf("No items selected. Invoice not generated.\n");
    }
    
    // Cleanup
    freeCustomerList(customerList);
    freeItemList(itemList);
    
    return 0;
}
