#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROD 100
#define MAX_CUST 200
#define MAX_CART 50
#define LOW_LIMIT 5
#define LOYALTY_AMT 5000

// Product Structure
typedef struct {
    int pid;
    char pname[40];
    float price;
    int stock;
} Product;

Product inventory[MAX_PROD];
int total_products = 0;

// Customer Structure
typedef struct {
    char mobile[12];
    char cname[40];
    float total_purchase;
    char loyalty[10];
} Customer;

Customer buyers[MAX_CUST];
int total_buyers = 0;

// Cart
int cart_pid[MAX_CART], cart_qty[MAX_CART];
int cart_count = 0;

// Date
char today[15];

// File Operations
void loadInventory();
void saveInventory();
void loadCustomers();
void saveCustomers();
void saveSale(float amount, int items);

// Utility
void clearBuffer() {
    while(getchar() != '\n');
}

void getTodayDate() {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(today, sizeof(today), "%d-%m-%Y", tm);
}

// Main Functions
void showLowStock();
void addProduct();
void updateProduct();
void removeProduct();
void listProducts();
Customer* getCustomer(char*);
void giveLoyalty(Customer*);
void addToCart();
float generateBill(Customer*);
void printReceipt(Customer*, float);
void dailyReport();

// ====================== MAIN ======================
int main() {
    int choice;

    loadInventory();
    loadCustomers();
    getTodayDate();

    printf("\n\t\t=====================================\n");
    printf("\t\t   SUPERMARKET MANAGEMENT SYSTEM\n");
    printf("\t\t=====================================\n");

    showLowStock();

    while(1) {
        printf("\n");
        printf("1. Add Product\n");
        printf("2. Update Product\n");
        printf("3. Delete Product\n");
        printf("4. View All Products\n");
        printf("5. New Sale (Checkout)\n");
        printf("6. Daily Sales Report\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");
        
        if(scanf("%d", &choice) != 1) {
            clearBuffer();
            printf("Invalid input! Try again.\n");
            continue;
        }

        switch(choice) {
            case 1: addProduct(); break;
            case 2: updateProduct(); break;
            case 3: removeProduct(); break;
            case 4: listProducts(); break;
            case 5: 
                cart_count = 0;
                addToCart();
                if(cart_count > 0) {
                    char mob[12], name[40];
                    printf("\nCustomer Mobile: ");
                    scanf("%s", mob);
                    printf("Customer Name: ");
                    clearBuffer();
                    fgets(name, 40, stdin);
                    name[strcspn(name, "\n")] = 0;

                    Customer *c = getCustomer(mob);
                    if(!c) {
                        strcpy(buyers[total_buyers].mobile, mob);
                        strcpy(buyers[total_buyers].cname, name);
                        buyers[total_buyers].total_purchase = 0;
                        strcpy(buyers[total_buyers].loyalty, "NO");
                        c = &buyers[total_buyers++];
                    }
                    float total = generateBill(c);
                    printReceipt(c, total);
                    saveInventory();
                    saveCustomers();
                }
                break;
            case 6: dailyReport(); break;
            case 7:
                saveInventory();
                saveCustomers();
                printf("\nSystem closed. Data saved.\n");
                return 0;
            default:
                printf("Wrong choice! Try again.\n");
        }
    }
    return 0;
}

// ====================== INVENTORY ======================
void loadInventory() {
    FILE *fp = fopen("inventory.txt", "r");
    if(!fp) return;

    char line[100];
    while(fgets(line, sizeof(line), fp)) {
        if(strlen(line) < 5) continue; 

        char *token;
        token = strtok(line, " ");  
        inventory[total_products].pid = atoi(token);

        token = strtok(NULL, " ");  
        strcpy(inventory[total_products].pname, token);

        char *rest = strtok(NULL, "\n");
        if(rest) {
            
            char *price_str = strtok(rest, " ");
            char *stock_str = strtok(NULL, " ");
            if(price_str && stock_str) {
                inventory[total_products].price = atof(price_str);
                inventory[total_products].stock = atoi(stock_str);
            }
        }

        total_products++;
    }
    fclose(fp);
}


void saveInventory() {
    FILE *fp = fopen("inventory.txt", "w");
    for(int i=0; i<total_products; i++) {
        fprintf(fp, "%d %s %.2f %d\n",
                inventory[i].pid, inventory[i].pname,
                inventory[i].price, inventory[i].stock);
    }
    fclose(fp);
}

void showLowStock() {
    printf("\n--- LOW STOCK ALERT ---\n");
    int found_low = 0;
    for(int i=0; i<total_products; i++) {
        if(inventory[i].stock < LOW_LIMIT) {
            printf("[ID:%d] %s - Only %d left!\n",
                   inventory[i].pid, inventory[i].pname, inventory[i].stock);
            found_low = 1;
        }
    }
    if(!found_low) {
        if(total_products >= 5)
            printf("All products are in good stock.\n");
        else
            printf("Some products have low stock.\n");
    }
}


void addProduct() {
    if(total_products >= MAX_PROD) {
        printf("Storage full!\n");
        return;
    }
    int id;
    printf("Enter Product ID: ");
    scanf("%d", &id);
    for(int i=0; i<total_products; i++) {
        if(inventory[i].pid == id) {
            printf("ID already exists!\n");
            return;
        }
    }
    inventory[total_products].pid = id;
    printf("Product Name: ");
    clearBuffer();
    fgets(inventory[total_products].pname, 40, stdin);
    inventory[total_products].pname[strcspn(inventory[total_products].pname, "\n")] = 0;
    printf("Price: ");
    scanf("%f", &inventory[total_products].price);
    printf("Initial Stock: ");
    scanf("%d", &inventory[total_products].stock);
    total_products++;
    saveInventory();
    printf("Product added successfully!\n");
}

void updateProduct() {
    int id;
    printf("Enter Product ID to update: ");
    scanf("%d", &id);
    for(int i=0; i<total_products; i++) {
        if(inventory[i].pid == id) {
            printf("Current: %s | Rs %.2f | Stock: %d\n",
                   inventory[i].pname, inventory[i].price, inventory[i].stock);
            printf("New Name: ");
            clearBuffer();
            fgets(inventory[i].pname, 40, stdin);
            inventory[i].pname[strcspn(inventory[i].pname, "\n")] = 0;
            printf("New Price: ");
            scanf("%f", &inventory[i].price);
            printf("Add Stock: ");
            int add; scanf("%d", &add);
            inventory[i].stock += add;
            saveInventory();
            printf("Product updated!\n");
            return;
        }
    }
    printf("Product not found!\n");
}

void removeProduct() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    for(int i=0; i<total_products; i++) {
        if(inventory[i].pid == id) {
            for(int j=i; j<total_products-1; j++) {
                inventory[j] = inventory[j+1];
            }
            total_products--;
            saveInventory();
            printf("Product removed!\n");
            return;
        }
    }
    printf("Not found!\n");
}

void listProducts() {
    printf("\n=== PRODUCT LIST ===\n");
    printf("ID\tNAME\t\t\tPRICE\tSTOCK\n");
    printf("----------------------------------------------------\n");
    for(int i=0; i<total_products; i++) {
        printf("%d\t%-20s\t%.2f\t%d\n",
               inventory[i].pid, inventory[i].pname,
               inventory[i].price, inventory[i].stock);
    }
}

// ====================== CUSTOMER & LOYALTY ======================
void loadCustomers() {
    FILE *fp = fopen("customers.txt", "r");
    if(!fp) return;
    while(fscanf(fp, "%11s %39[^\n] %f %9s",
           buyers[total_buyers].mobile,
           buyers[total_buyers].cname,
           &buyers[total_buyers].total_purchase,
           buyers[total_buyers].loyalty) == 4) {
        total_buyers++;
    }
    fclose(fp);
}

void saveCustomers() {
    FILE *fp = fopen("customers.txt", "w");
    for(int i=0; i<total_buyers; i++) {
        fprintf(fp, "%s %s %.2f %s\n",
                buyers[i].mobile, buyers[i].cname,
                buyers[i].total_purchase, buyers[i].loyalty);
    }
    fclose(fp);
}

Customer* getCustomer(char *mob) {
    for(int i=0; i<total_buyers; i++) {
        if(strcmp(buyers[i].mobile, mob) == 0) {
            return &buyers[i];
        }
    }
    return NULL;
}

void giveLoyalty(Customer *c) {
    if(c->total_purchase >= LOYALTY_AMT && strcmp(c->loyalty, "NO") == 0) {
        sprintf(c->loyalty, "VIP%03d", total_buyers);
        printf("\n*** LOYALTY CARD ISSUED: %s ***\n", c->loyalty);
    }
}

// ====================== CART & BILLING ======================
void addToCart() {
    int id, qty;
    while(1) {
        listProducts();
        printf("\nEnter Product ID (0 to stop): ");
        scanf("%d", &id);
        if(id == 0) break;

        int found = 0;
        for(int i=0; i<total_products; i++) {
            if(inventory[i].pid == id) {
                printf("Qty: ");
                scanf("%d", &qty);
                if(qty > inventory[i].stock) {
                    printf("Only %d available!\n", inventory[i].stock);
                } else {
                    cart_pid[cart_count] = id;
                    cart_qty[cart_count] = qty;
                    cart_count++;
                    inventory[i].stock -= qty;
                    found = 1;
                }
                break;
            }
        }
        if(!found) printf("Invalid ID!\n");
    }
}

float generateBill(Customer *c) {
    float subtotal = 0, tax = 0, discount = 0, final_amt = 0;

    printf("\n========== FINAL BILL ==========\n");
    printf("Customer: %s | %s\n", c->cname, c->mobile);
    printf("Date: %s\n", today);
    if(strcmp(c->loyalty, "NO") != 0) {
        printf("Loyalty: %s\n", c->loyalty);
    }
    printf("--------------------------------\n");
    printf("ITEM\t\tQTY\tRATE\tAMOUNT\n");
    printf("--------------------------------\n");

    for(int i=0; i<cart_count; i++) {
        for(int j=0; j<total_products; j++) {
            if(inventory[j].pid == cart_pid[i]) {
                float amt = cart_qty[i] * inventory[j].price;
                subtotal += amt;
                printf("%-15s %3d x %.2f = %.2f\n",
                       inventory[j].pname, cart_qty[i], inventory[j].price, amt);
                break;
            }
        }
    }

    tax = subtotal * 0.05;
    final_amt = subtotal + tax;

    if(strcmp(c->loyalty, "NO") != 0) {
        discount = final_amt * 0.10;
        final_amt -= discount;
        printf("Discount (10%%):      -%.2f\n", discount);
    }

    printf("--------------------------------\n");
    printf("Subtotal:             %.2f\n", subtotal);
    printf("Tax (5%%):             %.2f\n", tax);
    printf("FINAL AMOUNT:         %.2f\n", final_amt);
    printf("================================\n");

    c->total_purchase += final_amt;
    giveLoyalty(c);
    saveSale(final_amt, cart_count);
    return final_amt;
}

void printReceipt(Customer *c, float total) {
    char filename[50];
    sprintf(filename, "receipt_%s.txt", c->mobile);

    FILE *fp = fopen(filename, "w");
    fprintf(fp, "========== RECEIPT ==========\n");
    fprintf(fp, "Customer: %s\nMobile: %s\nDate: %s\n", c->cname, c->mobile, today);
    if(strcmp(c->loyalty, "NO") != 0) fprintf(fp, "Loyalty: %s\n", c->loyalty);
    fprintf(fp, "--------------------------------\n");
    fprintf(fp, "ITEM\t\tQTY\tAMOUNT\n");
    fprintf(fp, "--------------------------------\n");

    float sub = 0;
    for(int i=0; i<cart_count; i++) {
        for(int j=0; j<total_products; j++) {
            if(inventory[j].pid == cart_pid[i]) {
                float amt = cart_qty[i] * inventory[j].price;
                sub += amt;
                fprintf(fp, "%-15s %3d  %.2f\n", inventory[j].pname, cart_qty[i], amt);
                break;
            }
        }
    }
    float tax = sub * 0.05;
    float disc = (strcmp(c->loyalty, "NO") != 0) ? (sub + tax) * 0.10 : 0;
    fprintf(fp, "--------------------------------\n");
    fprintf(fp, "Subtotal: %.2f\nTax: %.2f\n", sub, tax);
    if(disc > 0){
	    fprintf(fp, "Discount: -%.2f\n", disc);
	    total -=disc;
	}
    fprintf(fp, "TOTAL: %.2f\n", total);
    fprintf(fp, "Thank You! Visit Again!\n");
    fclose(fp);

    printf("\nReceipt saved: %s\n", filename);
}

void saveSale(float amount, int items) {
    FILE *fp = fopen("sales.txt", "a");
    fprintf(fp, "%s %.2f %d\n", today, amount, items);
    fclose(fp);
}

void dailyReport() {
    printf("\n========== DAILY SALES REPORT ==========\n");
    printf("Date: %s\n", today);
    FILE *fp = fopen("sales.txt", "r");
    if(!fp) {
        printf("No sales today.\n");
        return;
    }

    char date[15];
    float amt;
    int qty;
    float total_rev = 0;
    int total_items = 0;

    while(fscanf(fp, "%14s %f %d", date, &amt, &qty) == 3) {
        if(strcmp(date, today) == 0) {
            total_rev += amt;
            total_items += qty;
        }
    }
    fclose(fp);

    printf("Total Revenue: Rs %.2f\n", total_rev);
    printf("Items Sold: %d\n", total_items);
    printf("========================================\n");
}
