#include "pharmatech.h"

/* Function to find max ID in inventory */

 void find_max_id(Item *r, int *next_id) 
{
    if (!r) return;
    if (r->id >= *next_id) *next_id = r->id + 1;
    find_max_id(r->left, next_id);
    find_max_id(r->right, next_id);
}

/* PharmaTech main: login & menu loop */

int main() {
     ensure_data_dir();

    /* load inventory & sales */
    Item *inventory = load_inventory_from_file("data/inventory.txt");
    Sale *sales = load_sales_from_file("data/sales.txt");

    /* simple login */
    char username[64], password[64];
    printf("╔════════════════════════════════╗\n");
    printf("║      Welcome to PharmaTech     ║\n");
    printf("╚════════════════════════════════╝\n\n");

    read_line("👤Username: ", username, sizeof(username));
    read_line("🔒Password: ", password, sizeof(password));

    if (strcmp(username, "admin") != 0 || strcmp(password, "admin123") != 0) {
        printf("❌Invalid credentials. Exiting.\n");
        return 0;
    }
    printf("✅Login successful. Welcome, %s!\n\n", username);

    int choice = 0;
    int next_id = 1001; /* default next item ID */

    /* find max ID in inventory */
    find_max_id(inventory, &next_id);

    while (1) {
       print_line();
       printf("╔════════════════════════════════════════╗\n");
       printf("║              PharmaTech Home           ║\n");
       printf("╚════════════════════════════════════════╝\n");
       printf("1️⃣  Add item\n");
       printf("2️⃣  About item (search)\n");
       printf("3️⃣  Total bill (generate bill)\n");
       printf("4️⃣  Item list\n");
       printf("5️⃣  Daily sales / sales history\n");
       printf("6️⃣  Delete or remove item\n");
       printf("7️⃣  Exit\n");
       printf("💡  Enter choice: ");


        if (scanf("%d", &choice) != 1) { flush_stdin(); continue;}
        flush_stdin();

        if (choice == 1) {
            /* add item */
             printf("═════════════════════════════════════════\n");
            char name[100], details[256], usecase[128], expiry[20], shelf[20];
            int qty;
            float price;
            read_line("📝Item name: ", name, sizeof(name));
            read_line("📝Short details: ", details, sizeof(details));
            read_line("💊Use / purpose: ", usecase, sizeof(usecase));
            printf("💰Price: "); scanf("%f", &price); flush_stdin();
            read_line("📅Expiry (DD-MM-YYYY): ", expiry, sizeof(expiry));
            read_line("📦Shelf no.: ", shelf, sizeof(shelf));
            printf("🔢Quantity: "); scanf("%d", &qty); flush_stdin();
            Item *node = new_item_node(next_id++, name, details, usecase, price, expiry, shelf, qty);
            inventory = insert_item(inventory, node);
            save_inventory_to_file(inventory, "data/inventory.txt");
            printf("\n===✅Item added with ID %d.===\n", node->id);
        } else if (choice == 2) {
            /* search */
             printf("═════════════════════════════════════════\n");
            char sname[100];
            read_line("🔍Enter item name to search: ", sname, sizeof(sname));
            Item *found = search_item_by_name(inventory, sname);
            if (!found) {
                printf("❌Item not found by name. Try searching by ID? (y/n): ");
                char c = getchar(); flush_stdin();
                if (c == 'y' || c == 'Y') {
                    int id; printf("🆔Enter ID: "); 
                    if (scanf("%d", &id) == 1) { flush_stdin(); found = search_item_by_id(inventory, id); }
                }
            }
            if (found) {
                printf("\n------------📄Item Details:------------\n");
                printf("╔════════════════════════════════════╗\n");
                printf("║ ID      : %d\n", found->id);
                printf("║ Name    : %s\n", found->name);
                printf("║ Details : %s\n", found->details);
                printf("║ Use     : %s\n", found->usecase);
                printf("║ Price   : ₹%.2f\n", found->price);
                printf("║ Expiry  : %s\n", found->expiry);
                printf("║ Shelf   : %s\n", found->shelf);
                printf("║ Quantity: %d\n", found->quantity);
                printf("╚════════════════════════════════════╝\n");
            } else {
                printf("❌Item not found.\n");
            }
        } else if (choice == 3) {
            /* billing flow: store info fixed, enter customer name, then add items, generate bill */
            printf("═════════════════════════════════════════\n");
            char store_name[128] = "PharmaTech - Main Store";
            char customer[100];
            read_line("👤Customer name: ", customer, sizeof(customer));
            CartItem *cart = NULL;
            while (1) {
                int iid, qty;
                printf("🆔Enter Item ID to add to cart (0 to stop): ");
                if (scanf("%d", &iid) != 1) { flush_stdin(); continue; }
                flush_stdin();
                if (iid == 0) break;
                printf("🔢Quantity: ");
                if (scanf("%d", &qty) != 1) { flush_stdin(); continue; }
                flush_stdin();
                int ok = 0;
                cart = add_to_cart(cart, inventory, iid, qty, &ok);
                if (ok) printf("\n✅Added to cart.\n");
                else printf("❌Failed to add.\n");
                printf("Add another? (y/n): ");
                char c = getchar(); flush_stdin();
                if (c == 'n' || c == 'N') break;
            }
            printf("Generate bill now? (y/n): ");
            char g = getchar(); flush_stdin();
            if (g == 'y' || g == 'Y') {
                float total = generate_bill_and_update_inventory(cart, &inventory, store_name, customer, &sales);
                printf("🧾Bill generated. Total: ₹%.2f\n", total);
            } else {
                printf("❌Bill cancelled. Cart discarded.\n");
            }
            free_cart(cart);
        } else if (choice == 4) {
            /* item list */
            printf("═════════════════════════════════════════\n");
            printf("--------------------📋Current Inventory:---------------------\n");
            display_items_inorder(inventory);
        } else if (choice == 5) {
            /* sales history */
            printf("═════════════════════════════════════════\n");
            printf("\n---------------------📊Sales history:----------------------\n");
            display_sales(sales);
            /* also compute today's total */
            /* get today's date prefix dd-mm-yyyy */
            char today[16];
            time_t t = time(NULL);
            struct tm tm = *localtime(&t);
            snprintf(today, sizeof(today), "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon+1, tm.tm_year+1900);
            /* open file data/sales.txt and sum sales with today's date as prefix */
            FILE *f = fopen("data/sales.txt", "r");
            if (!f) { printf("❌No sales file yet.\n"); continue; }
            char line[1024];
            float total_today = 0.0f;
            int count_today = 0;
            while (fgets(line, sizeof(line), f)) {
                if (strncmp(line, "SALE|", 5) == 0) {
                    /* parse header */
                    char *p = line + 5;
                    char *tok = strtok(p, "|");
                    char dt[64] = ""; /* datetime */
                    tok = strtok(NULL, "|"); if (tok) strncpy(dt, tok, sizeof(dt)-1);
                    /* match date prefix */
                    if (strncmp(dt, today, strlen(today)) == 0) {
                        /* fetch amount */
                        tok = strtok(NULL, "|"); /* customer */
                        tok = strtok(NULL, "|"); /* amount */
                        if (tok) {
                            float a = atof(tok);
                            total_today += a;
                            count_today++;
                        }
                    }
                }
            }
            fclose(f);
            printf("📅Total sales today (%s): %d transactions | ₹%.2f\n", today, count_today, total_today);
        } else if (choice == 6) {
            /* delete item by name or id */
            printf("═════════════════════════════════════════\n");
            printf("❌Delete by 1) Name or 2) ID ? ");
            int opt; if (scanf("%d", &opt) != 1) { flush_stdin(); continue; }
            flush_stdin();
            int deleted = 0;
            if (opt == 1) {
                char nm[100];
                read_line("Enter name to delete: ", nm, sizeof(nm));
                inventory = delete_item_by_name(inventory, nm, &deleted);
            } else {
                int id; printf("Enter ID to delete: "); if (scanf("%d", &id) != 1) { flush_stdin(); continue; }
                flush_stdin();
                inventory = delete_item_by_id(inventory, id, &deleted);
            }
            if (deleted) {
                printf("\n✅Item removed.\n");
                save_inventory_to_file(inventory, "data/inventory.txt");
            } else {
                printf("❌Item not found; nothing deleted.\n");
            }
        } else if (choice == 7) {
            printf("═════════════════════════════════════════\n");
            printf("👋Exiting. Goodbye!\n");
            save_inventory_to_file(inventory, "data/inventory.txt");
            /* free resources */
            free_inventory(inventory);
            free_sales(sales);
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
