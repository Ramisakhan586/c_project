#include <stdio.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
    char expiry[15];   // dd/mm/yyyy
};

struct Receipt {
    int receiptNo;
    int productID;
    int quantitySold;
    float totalAmount;
};

// -------------------- Preload Products --------------------
void preloadProducts() {
    struct Product products[20] = {
        {1, "Pen", 100, 10.00, "12/12/2027"}, {2, "Notebook", 50, 35.00, "10/10/2028"},
        {3, "Marker", 75, 20.00, "05/05/2027"}, {4, "Eraser", 200, 5.00, "01/01/2029"},
        {5, "Pencil", 150, 8.00, "11/11/2027"}, {6, "Sharpener", 80, 12.00, "09/09/2028"},
        {7, "Ruler", 60, 15.00, "08/08/2028"}, {8, "Glue", 40, 25.00, "06/06/2026"},
        {9, "Calculator", 20, 500.00, "12/12/2030"}, {10, "GeometryBox", 15, 350.00, "10/10/2029"},

        {11, "Chocolate", 100, 25.00, "15/03/2026"}, {12, "Cookies", 150, 15.00, "20/04/2026"},
        {13, "Chips", 120, 20.00, "18/05/2026"}, {14, "JuiceBox", 80, 50.00, "12/02/2026"},
        {15, "SoftDrink", 90, 40.00, "30/01/2026"}, {16, "Candy", 200, 5.00, "25/12/2026"},
        {17, "Biscuit", 180, 12.00, "14/06/2026"}, {18, "Sandwich", 60, 60.00, "02/01/2026"},
        {19, "CakeSlice", 50, 80.00, "28/12/2025"}, {20, "Muffin", 40, 70.00, "05/01/2026"}
    };

    FILE *fp = fopen("inventory.dat", "rb");

    if(fp == NULL) {
        fp = fopen("inventory.dat", "wb");
        for (int i = 0; i < 20; i++)
            fwrite(&products[i], sizeof(struct Product), 1, fp);
    }

    fclose(fp);
}

// -------------------- Add Product --------------------
void addProduct() {
    struct Product p;
    FILE *fp = fopen("inventory.dat", "ab");

    printf("Enter Product ID: ");
    scanf("%d", &p.id);
    printf("Enter Product Name: ");
    scanf("%s", p.name);
    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);
    printf("Enter Price: ");
    scanf("%f", &p.price);
    printf("Enter Expiry Date (dd/mm/yyyy): ");
    scanf("%s", p.expiry);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("\nProduct Added Successfully!\n");
}

// -------------------- View Products --------------------
void viewProducts() {
    struct Product p;
    FILE *fp = fopen("inventory.dat", "rb");

    printf("\n-------------------------------------------------------------\n");
    printf("%-5s %-15s %-8s %-10s %-12s %-12s\n", "ID", "Name", "Qty", "Price(BDT)", "Expiry", "Status");
    printf("-------------------------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp)) {
        char status[15] = "OK";
        if(p.quantity < 20) strcpy(status, "LOW STOCK!");

        printf("%-5d %-15s %-8d %-10.2f %-12s %-12s\n", p.id, p.name, p.quantity, p.price, p.expiry, status);
    }

    printf("-------------------------------------------------------------\n");

    fclose(fp);
}

// -------------------- Search Product --------------------
void searchProduct() {
    struct Product p;
    char name[50];
    int id, found = 0, choice;
    FILE *fp = fopen("inventory.dat","rb");

    printf("\nSearch by:\n1. Product ID\n2. Product Name\nEnter choice: ");
    scanf("%d",&choice);

    if(choice == 1) {
        printf("Enter Product ID: ");
        scanf("%d",&id);

        while(fread(&p,sizeof(p),1,fp)) {
            if(p.id == id) {
                found = 1;
                printf("\nProduct Found!\n");
                printf("------------------------------\n");
                printf("ID       : %d\n",p.id);
                printf("Name     : %s\n",p.name);
                printf("Quantity : %d\n",p.quantity);
                printf("Price    : %.2f\n",p.price);
                printf("Expiry   : %s\n", p.expiry);
                if(p.quantity < 20) printf("Status   : LOW STOCK!\n");
                else printf("Status   : OK\n");
                break;
            }
        }
    }
    else if(choice == 2) {
        printf("Enter Product Name: ");
        scanf("%s", name);

        while(fread(&p,sizeof(p),1,fp)) {
            if(strcmp(p.name,name) == 0) {
                found = 1;
                printf("\nProduct Found!\n");
                printf("------------------------------\n");
                printf("ID       : %d\n",p.id);
                printf("Name     : %s\n",p.name);
                printf("Quantity : %d\n",p.quantity);
                printf("Price    : %.2f\n",p.price);
                printf("Expiry   : %s\n", p.expiry);
                if(p.quantity < 20) printf("Status   : LOW STOCK!\n");
                else printf("Status   : OK\n");
                break;
            }
        }
    }
    if(!found) printf("\nProduct Not Found!\n");

    fclose(fp);
}

// -------------------- Update Product --------------------
void updateProduct() {
    struct Product p;
    int id, found = 0;
    FILE *fp = fopen("inventory.dat","rb+");

    printf("Enter Product ID to update: ");
    scanf("%d",&id);

    while(fread(&p,sizeof(p),1,fp)) {
        if(p.id == id) {
            found = 1;
            printf("Old Quantity: %d\n", p.quantity);
            printf("Enter New Quantity: ");
            scanf("%d", &p.quantity);
            printf("Enter New Expiry Date (dd/mm/yyyy): ");
            scanf("%s", p.expiry);

            fseek(fp, -sizeof(p), SEEK_CUR);
            fwrite(&p, sizeof(p), 1, fp);

            printf("\nProduct Updated Successfully!\n");
            break;
        }
    }
    if(!found) printf("Product Not Found!\n");

    fclose(fp);
}

// -------------------- Delete Product --------------------
void deleteProduct() {
    struct Product p;
    int id;
    FILE *fp = fopen("inventory.dat", "rb");
    FILE *temp = fopen("temp.dat","wb");

    printf("Enter Product ID to delete: ");
    scanf("%d",&id);

    while(fread(&p,sizeof(p),1,fp)) {
        if(p.id != id)
            fwrite(&p,sizeof(p),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("inventory.dat");
    rename("temp.dat", "inventory.dat");

    printf("\nProduct Deleted Successfully!\n");
}

// -------------------- Create Receipt --------------------
void createReceipt() {
    struct Product p;
    struct Receipt r;

    FILE *fp = fopen("inventory.dat","rb+");
    FILE *fr = fopen("receipt.dat","ab");

    int found, id, qty, n;
    float subtotal = 0, vat, grand;

    char customer[50];
    char date[15];

    printf("Enter Receipt Number: ");
    scanf("%d", &r.receiptNo);

    printf("Customer Name: ");
    scanf(" %[^\n]", customer);

    printf("Date (dd/mm/yy): ");
    scanf("%s", date);

    printf("How many products? ");
    scanf("%d", &n);

    printf("\n=====================================\n");
    printf("Receipt ID  : %d\n", r.receiptNo);
    printf("Customer    : %s\n", customer);
    printf("Date        : %s\n", date);
    printf("-------------------------------------\n");
    printf("%-15s %-5s %-8s %-8s\n", "Product", "Qty", "Price", "Total");
    printf("-------------------------------------\n");

    for(int i=0; i<n; i++) {
        printf("\nEnter Product ID: ");
        scanf("%d", &id);
        printf("Quantity: ");
        scanf("%d", &qty);

        found = 0;
        rewind(fp);

        while(fread(&p,sizeof(p),1,fp)) {
            if(p.id == id) {
                found = 1;

                if(qty > p.quantity) {
                    printf("Not enough stock! Available: %d\n", p.quantity);
                    break;
                }

                float total = qty * p.price;
                subtotal += total;

                printf("%-15s %-5d %-8.2f %-8.2f\n",
                    p.name, qty, p.price, total);

                p.quantity -= qty;
                fseek(fp,-sizeof(p),SEEK_CUR);
                fwrite(&p,sizeof(p),1,fp);

                r.productID = p.id;
                r.quantitySold = qty;
                r.totalAmount = total;
                fwrite(&r,sizeof(r),1,fr);

                break;
            }
        }
        if(!found) printf("Product Not Found!\n");
    }

    vat = subtotal * 0.05;
    grand = subtotal + vat;

    printf("-------------------------------------\n");
    printf("Subtotal    : %.2f\n", subtotal);
    printf("VAT (5%%)    : %.2f\n", vat);
    printf("Grand Total : %.2f\n", grand);
    printf("=====================================\n\n");

    fclose(fp);
    fclose(fr);
}

// -------------------- View Receipts --------------------
void viewReceipts() {
    struct Receipt r;
    FILE *fr = fopen("receipt.dat","rb");

    int currentReceipt = -1;
    float subtotal = 0;

    printf("\n================ RECEIPT LIST ================\n");

    while(fread(&r,sizeof(r),1,fr)) {
        if(r.receiptNo != currentReceipt) {
            if(currentReceipt != -1) { 
                float vat = subtotal * 0.05;
                float grand = subtotal + vat;
                printf("Subtotal : %.2f\nVAT(5%%) : %.2f\nTotal Paid : %.2f\n", subtotal, vat, grand);
                printf("--------------------------------------------\n");
            }
            currentReceipt = r.receiptNo;
            subtotal = 0;
            printf("Receipt No: %d\n", r.receiptNo);
            printf("%-10s %-5s %-10s %-10s\n", "ProductID", "Qty", "Price", "Total");
        }

        float itemTotal = r.totalAmount;
        subtotal += itemTotal;
        printf("%-10d %-5d %-10.2f %-10.2f\n", r.productID, r.quantitySold, r.totalAmount / r.quantitySold, itemTotal);
    }

    // Last receipt summary
    if(currentReceipt != -1) {
        float vat = subtotal * 0.05;
        float grand = subtotal + vat;
        printf("Subtotal : %.2f\nVAT(5%%) : %.2f\nTotal Paid : %.2f\n", subtotal, vat, grand);
        printf("=============================================\n");
    }

    fclose(fr);
}

// -------------------- Main Menu --------------------
int main() {
    preloadProducts();
    int choice;

    while(1) {
        printf("\n===========================================\n");
        printf("     SMART INVENTORY & BILLING SYSTEM\n");
        printf("===========================================\n");
        printf("1. Add New Product\n");
        printf("2. View All Products\n");
        printf("3. Search Product (ID/Name)\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("-------------------------------------------\n");
        printf("6. Create Money Receipt\n");
        printf("7. View All Receipts\n");
        printf("-------------------------------------------\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateProduct(); break;
            case 5: deleteProduct(); break;
            case 6: createReceipt(); break;
            case 7: viewReceipts(); break;
            case 8: return 0;
            default: printf("Invalid Choice!\n");
        }
    }
}
