#ifndef PHARMATECH_H
#define PHARMATECH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------- Item (BST node) ---------- */
typedef struct Item {
    int id;
    char name[100];
    char details[256];
    char usecase[128];
    float price;
    char expiry[20];   // format DD-MM-YYYY
    char shelf[20];
    int quantity;
    struct Item *left, *right;
} Item;

/* ---------- Cart item for billing (linked list) ---------- */
typedef struct CartItem {
    int id;
    char name[100];
    int qty;
    float price;
    float amount;
    struct CartItem *next;
} CartItem;

/* ---------- Sale and SaleItem (for history) ---------- */
typedef struct SaleItem {
    int id;
    char name[100];
    int qty;
    float price;
    float amount;
    struct SaleItem *next;
} SaleItem;

typedef struct Sale {
    char store_name[128];
    char datetime[64];
    char customer[100];
    SaleItem *items; 
    float total_amount;
    struct Sale *next;
} Sale;

/* ---------- Function prototypes ---------- */
/* inventory.c */
Item* load_inventory_from_file(const char *path);
int save_inventory_to_file(Item *root, const char *path);
Item* insert_item(Item *root, Item *node);
Item* new_item_node(int id, const char *name, const char *details, const char *usecase,
                    float price, const char *expiry, const char *shelf, int qty);
Item* search_item_by_name(Item *root, const char *name);
Item* search_item_by_id(Item *root, int id);
void display_items_inorder(Item *root);
Item* delete_item_by_name(Item *root, const char *name, int *deleted);
Item* delete_item_by_id(Item *root, int id, int *deleted);
void free_inventory(Item *root);

/* billing.c */
CartItem* add_to_cart(CartItem *cart, Item *inventory_root, int item_id, int qty, int *ok);
void free_cart(CartItem *cart);
void print_cart(CartItem *cart);
float generate_bill_and_update_inventory(CartItem *cart, Item **inventory_root_ptr, const char *store_name, const char *customer_name, Sale **sales_head);

/* sales.c */
Sale* load_sales_from_file(const char *path);
int save_sale_to_file(const Sale *sale, const char *path);
void add_sale_to_list(Sale **head, Sale *s);
void display_sales(Sale *head);
void free_sales(Sale *head);
Sale* create_sale_record(const char *store_name, const char *customer, CartItem *cart, float total);

/* utils.c */
void flush_stdin();
void read_line(const char *prompt, char *buffer, int size);
int stricmp_nocase(const char *a, const char *b);
void print_line();
void ensure_data_dir();
char* current_datetime_str(char *out_buf, int bufsize);

#endif
