#include "pharmatech.h"

/* BST utility: insert, search, delete, inorder display */
/* NOTE: inventory stored in data/inventory.txt as CSV:
   id,name,details,usecase,price,expiry,shelf,quantity
*/

Item* new_item_node(int id, const char *name, const char *details, const char *usecase,
                    float price, const char *expiry, const char *shelf, int qty) {
    Item *n = (Item*)malloc(sizeof(Item));
    if (!n) { perror("malloc"); return NULL; }
    n->id = id;
    strncpy(n->name, name, sizeof(n->name)-1); n->name[sizeof(n->name)-1] = '\0';
    strncpy(n->details, details, sizeof(n->details)-1); n->details[sizeof(n->details)-1] = '\0';
    strncpy(n->usecase, usecase, sizeof(n->usecase)-1); n->usecase[sizeof(n->usecase)-1] = '\0';
    n->price = price;
    strncpy(n->expiry, expiry, sizeof(n->expiry)-1); n->expiry[sizeof(n->expiry)-1] = '\0';
    strncpy(n->shelf, shelf, sizeof(n->shelf)-1); n->shelf[sizeof(n->shelf)-1] = '\0';
    n->quantity = qty;
    n->left = n->right = NULL;
    return n;
}

/* insert by name (case-insensitive) */
Item* insert_item(Item *root, Item *node) {
    if (!node) return root;
    if (!root) return node;
    int cmp = stricmp_nocase(node->name, root->name);
    if (cmp < 0) root->left = insert_item(root->left, node);
    else if (cmp > 0) root->right = insert_item(root->right, node);
    else {
        /* same name: update fields (we'll keep ID unchanged) */
        root->quantity += node->quantity;
        root->price = node->price;
        strncpy(root->details, node->details, sizeof(root->details)-1);
        strncpy(root->usecase, node->usecase, sizeof(root->usecase)-1);
        strncpy(root->expiry, node->expiry, sizeof(root->expiry)-1);
        strncpy(root->shelf, node->shelf, sizeof(root->shelf)-1);
        free(node);
    }
    return root;
}

Item* search_item_by_name(Item *root, const char *name) {
    if (!root) return NULL;
    int cmp = stricmp_nocase(name, root->name);
    if (cmp == 0) return root;
    else if (cmp < 0) return search_item_by_name(root->left, name);
    else return search_item_by_name(root->right, name);
}

Item* search_item_by_id(Item *root, int id) {
    if (!root) return NULL;
    if (root->id == id) return root;
    Item *l = search_item_by_id(root->left, id);
    if (l) return l;
    return search_item_by_id(root->right, id);
}

void display_items_inorder(Item *root) {
    if (!root) return;
    display_items_inorder(root->left);
printf("╔════════════════════════════════════════════════════════╗\n");
printf("║ ID: %-4d │ Name: %-15.15s│ Price: ₹%-6.2f       ║\n",
       root->id, root->name, root->price);
printf("║ Qty: %-6.6d │ Shelf: %-4.4s │ Expiry: %-10.10s      ║\n",
       root->quantity, root->shelf, root->expiry);
printf("║ Details: %-42.42s    ║\n", root->details);
printf("║ Use / Purpose: %-37.37s   ║\n", root->usecase);
printf("╚════════════════════════════════════════════════════════╝\n");

    display_items_inorder(root->right);
}

/* helper find min node */
static Item* find_min(Item* node) {
    Item* cur = node;
    while (cur && cur->left) cur = cur->left;
    return cur;
}

/* delete by name */
Item* delete_item_by_name(Item *root, const char *name, int *deleted) {
    if (!root) return NULL;
    int cmp = stricmp_nocase(name, root->name);
    if (cmp < 0) root->left = delete_item_by_name(root->left, name, deleted);
    else if (cmp > 0) root->right = delete_item_by_name(root->right, name, deleted);
    else {
        /* found */
        *deleted = 1;
        if (!root->left) {
            Item *r = root->right;
            free(root);
            return r;
        } else if (!root->right) {
            Item *l = root->left;
            free(root);
            return l;
        } else {
            Item *minr = find_min(root->right);
            /* copy minr's data into root */
            root->id = minr->id;
            strncpy(root->name, minr->name, sizeof(root->name)-1);
            strncpy(root->details, minr->details, sizeof(root->details)-1);
            strncpy(root->usecase, minr->usecase, sizeof(root->usecase)-1);
            root->price = minr->price;
            strncpy(root->expiry, minr->expiry, sizeof(root->expiry)-1);
            strncpy(root->shelf, minr->shelf, sizeof(root->shelf)-1);
            root->quantity = minr->quantity;
            /* delete minr node from right subtree */
            root->right = delete_item_by_name(root->right, minr->name, deleted); 
            /* note: deleted may be set again but it's fine */
        }
    }
    return root;
}

/* delete by id: search for item with id to get name then delete by name */
Item* delete_item_by_id(Item *root, int id, int *deleted) {
    Item *node = search_item_by_id(root, id);
    if (!node) {
        *deleted = 0;
        return root;
    }
    return delete_item_by_name(root, node->name, deleted);
}

/* save inventory as CSV in-order */
static int save_inorder(Item *root, FILE *f) {
    if (!root) return 0;
    if (save_inorder(root->left, f)) return 1;
    /* CSV: id,name,details,usecase,price,expiry,shelf,quantity */
    fprintf(f, "%d,%s,%s,%s,%.2f,%s,%s,%d\n",
            root->id, root->name, root->details, root->usecase,
            root->price, root->expiry, root->shelf, root->quantity);
    if (save_inorder(root->right, f)) return 1;
    return 0;
}

int save_inventory_to_file(Item *root, const char *path) {
    FILE *f = fopen(path, "w");
    if (!f) { perror("fopen save"); return 0; }
    save_inorder(root, f);
    fclose(f);
    return 1;
}

/* load inventory from CSV file */
Item* load_inventory_from_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return NULL;
    Item *root = NULL;
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '\n' || line[0] == '\0') continue;
        /* parse CSV line, handle commas; assume no commas in fields */
        int id, qty;
        float price;
        char name[100], details[256], usecase[128], expiry[32], shelf[32];
        /* trim newline */
        line[strcspn(line, "\r\n")] = 0;
        /* use sscanf (fields without commas) */
        char *p = line;
        char *tok;
        /* id */
        tok = strtok(p, ","); if (!tok) continue; id = atoi(tok);
        /* name */
        tok = strtok(NULL, ","); if (!tok) continue; strncpy(name, tok, sizeof(name));
        /* details */
        tok = strtok(NULL, ","); if (!tok) continue; strncpy(details, tok, sizeof(details));
        /* usecase */
        tok = strtok(NULL, ","); if (!tok) continue; strncpy(usecase, tok, sizeof(usecase));
        /* price */
        tok = strtok(NULL, ","); if (!tok) continue; price = atof(tok);
        /* expiry */
        tok = strtok(NULL, ","); if (!tok) continue; strncpy(expiry, tok, sizeof(expiry));
        /* shelf */
        tok = strtok(NULL, ","); if (!tok) continue; strncpy(shelf, tok, sizeof(shelf));
        /* qty */
        tok = strtok(NULL, ","); if (!tok) continue; qty = atoi(tok);
        /* create node and insert */
        Item *node = new_item_node(id, name, details, usecase, price, expiry, shelf, qty);
        root = insert_item(root, node);
    }
    fclose(f);
    return root;
}

/* free inventory memory */
void free_inventory(Item *root) {
    if (!root) return;
    free_inventory(root->left);
    free_inventory(root->right);
    free(root);
}