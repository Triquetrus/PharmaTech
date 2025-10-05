#include "pharmatech.h"

/* sales file format (append) example:
SALE|StoreName|datetime|Customer|total
ITEM|id|name|qty|price|amount
ITEM|...
ENDSALE
*/

Sale* load_sales_from_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return NULL;
    Sale *head = NULL;
    char line[1024];
    Sale *current = NULL;
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strncmp(line, "SALE|", 5) == 0) {
            Sale *s = (Sale*)malloc(sizeof(Sale));
            memset(s, 0, sizeof(Sale));
            s->items = NULL;
            s->next = head;
            head = s;
            current = s;
            /* parse header */
            char *p = line + 5;
            char *tok = strtok(p, "|");
            if (tok) strncpy(s->store_name, tok, sizeof(s->store_name)-1);
            tok = strtok(NULL, "|");
            if (tok) strncpy(s->datetime, tok, sizeof(s->datetime)-1);
            tok = strtok(NULL, "|");
            if (tok) strncpy(s->customer, tok, sizeof(s->customer)-1);
            tok = strtok(NULL, "|");
            if (tok) s->total_amount = atof(tok);
        } else if (strncmp(line, "ITEM|", 5) == 0 && current) {
            char *p = line + 5;
            char *tok;
            tok = strtok(p, "|");
            int id = tok ? atoi(tok) : 0;
            tok = strtok(NULL, "|");
            char name[100] = ""; if (tok) strncpy(name, tok, sizeof(name)-1);
            tok = strtok(NULL, "|");
            int qty = tok ? atoi(tok) : 0;
            tok = strtok(NULL, "|");
            float price = tok ? atof(tok) : 0.0f;
            tok = strtok(NULL, "|");
            float amount = tok ? atof(tok) : 0.0f;
            SaleItem *it = (SaleItem*)malloc(sizeof(SaleItem));
            it->id = id; strncpy(it->name, name, sizeof(it->name)-1);
            it->qty = qty; it->price = price; it->amount = amount;
            it->next = current->items;
            current->items = it;
        } else if (strncmp(line, "ENDSALE", 7) == 0) {
            current = NULL;
        }
    }
    fclose(f);
    return head;
}

int save_sale_to_file(const Sale *sale, const char *path) {
    FILE *f = fopen(path, "a");
    if (!f) return 0;
    fprintf(f, "SALE|%s|%s|%s|%.2f\n", sale->store_name, sale->datetime, sale->customer, sale->total_amount);
    /* write items */
    SaleItem *it = sale->items;
    while (it) {
        fprintf(f, "ITEM|%d|%s|%d|%.2f|%.2f\n", it->id, it->name, it->qty, it->price, it->amount);
        it = it->next;
    }
    fprintf(f, "ENDSALE\n");
    fclose(f);
    return 1;
}

void add_sale_to_list(Sale **head, Sale *s) {
    if (!s) return;
    s->next = *head;
    *head = s;
}

void display_sales(Sale *head) {
    Sale *cur = head;
    if (!cur) {
        printf("No sales recorded yet.\n");
        return;
    }
    while (cur) {
       
        printf("\n════════════════════════════════════════════════════════════\n");
        printf("Store: %s\n", cur->store_name);
        printf("Date/Time: %s\n", cur->datetime);
        printf("Customer: %s\n", cur->customer);
        printf("Total: ₹%.2f\n", cur->total_amount);
        printf("════════════════════════════════════════════════════════════\n");
        printf("ID   ✦ Name ✦              Qty  Price     Amount\n");
        printf("════════════════════════════════════════════════════════════\n");

        SaleItem *it = cur->items;
        while (it) {
            printf("%-4d ✦ %-20s %-5d ₹%-8.2f ₹%-8.2f\n",
                   it->id, it->name, it->qty, it->price, it->amount);
            it = it->next;
        }
         printf("════════════════════════════════════════════════════════════\n\n");
        cur = cur->next;
    }
}

/* free memory */
void free_sales(Sale *head) {
    while (head) {
        SaleItem *it = head->items;
        while (it) {
            SaleItem *tmp = it->next;
            free(it);
            it = tmp;
        }
        Sale *tmp = head->next;
        free(head);
        head = tmp;
    }
}

/* create sale from cart */
Sale* create_sale_record(const char *store_name, const char *customer, CartItem *cart, float total) {
    Sale *s = (Sale*)malloc(sizeof(Sale));
    memset(s, 0, sizeof(Sale));
    strncpy(s->store_name, store_name, sizeof(s->store_name)-1);
    strncpy(s->customer, customer, sizeof(s->customer)-1);
    char dt[64];
    current_datetime_str(dt, sizeof(dt));
    strncpy(s->datetime, dt, sizeof(s->datetime)-1);
    s->total_amount = total;
    s->items = NULL;
    /* copy cart items into sale items (reverse order, it's fine) */
    CartItem *c = cart;
    while (c) {
        SaleItem *si = (SaleItem*)malloc(sizeof(SaleItem));
        si->id = c->id;
        strncpy(si->name, c->name, sizeof(si->name)-1);
        si->qty = c->qty;
        si->price = c->price;
        si->amount = c->amount;
        si->next = s->items;
        s->items = si;
        c = c->next;
    }
    s->next = NULL;
    return s;
}
