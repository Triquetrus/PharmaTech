#include "pharmatech.h"

/* cart functions: add to cart, print, free, generate bill */

CartItem* add_to_cart(CartItem *cart, Item *inventory_root, int item_id, int qty, int *ok) {
    *ok = 0;
    Item *it = search_item_by_id(inventory_root, item_id);
    if (!it) {
        printf("Item with ID %d not found in inventory.\n", item_id);
        return cart;
    }
    if (qty <= 0) {
        printf("Quantity must be positive.\n");
        return cart;
    }
    if (it->quantity < qty) {
        printf("Only %d units available for %s.\n", it->quantity, it->name);
        return cart;
    }
    /* check if already in cart: increase qty if present but check availability */
    CartItem *cur = cart;
    while (cur) {
        if (cur->id == item_id) {
            if (it->quantity < cur->qty + qty) {
                printf("Not enough stock to add %d more. Available: %d\n", qty, it->quantity - cur->qty);
                return cart;
            }
            cur->qty += qty;
            cur->amount = cur->qty * cur->price;
            *ok = 1;
            return cart;
        }
        cur = cur->next;
    }
    /* add new */
    CartItem *ci = (CartItem*)malloc(sizeof(CartItem));
    ci->id = item_id;
    strncpy(ci->name, it->name, sizeof(ci->name)-1);
    ci->qty = qty;
    ci->price = it->price;
    ci->amount = qty * it->price;
    ci->next = cart;
    *ok = 1;
    return ci;
}

void free_cart(CartItem *cart) {
    while (cart) {
        CartItem *tmp = cart->next;
        free(cart);
        cart = tmp;
    }
}

void print_cart(CartItem *cart) {
    if (!cart) {
        printf("Cart empty.\n");
        return;
    }
    printf("Items in cart:\n");
    CartItem *c = cart;
    float subtotal = 0;
    while (c) {
        printf("  - %s (ID:%d) x%d @ ₹%.2f = ₹%.2f\n", c->name, c->id, c->qty, c->price, c->amount);
        subtotal += c->amount;
        c = c->next;
    }
    printf("Subtotal: ₹%.2f\n", subtotal);
}

/* generate bill: print bill, update inventory quantities, create sale record & save */
float generate_bill_and_update_inventory(CartItem *cart, Item **inventory_root_ptr, const char *store_name, const char *customer_name, Sale **sales_head) {
    if (!cart) {
        printf("Cart empty — nothing to bill.\n");
        return 0.0f;
    }

    float subtotal = 0.0f;
    CartItem *c = cart;
    while (c) { subtotal += c->amount; c = c->next; }

    float gst_rate = 0.05f; // 5% GST
    float gst_amount = subtotal * gst_rate;
    float total = subtotal + gst_amount;

    // Print bill
    printf("\n⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘\n");
    printf("\t%s\n", store_name);
    char dt[64]; current_datetime_str(dt, sizeof(dt));
    printf("\tDate/Time: %s\n", dt);
    printf("\tCustomer: %s\n", customer_name);
    printf("⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘\n");
    printf("%-4s ✦ %-20s ✦ %-5s ✦ %-6s ✦ %-8s\n", "ID", "Name", "Qty", "GST%", "Amount");
    printf("⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘\n");
    
    c = cart;
    while (c) {
        float item_gst = c->amount * gst_rate;
        printf("%-4d ✦ %-20s ✦ %-5d ✦ %-6.1f ✦ ₹%-8.2f\n", c->id, c->name, c->qty, gst_rate*100, c->amount + item_gst);
        c = c->next;
    }

    printf("⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘\n");
    printf("Subtotal: ₹%.2f\n", subtotal);
    printf("GST 5%%:   ₹%.2f\n", gst_amount);
    printf("Total:    ₹%.2f\n", total);
    printf("⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘\n");
    printf("Thank you! Visit again.\n\n");

    // Update inventory: reduce quantities
    c = cart;
    while (c) {
        Item *it = search_item_by_id(*inventory_root_ptr, c->id);
        if (it) {
            it->quantity -= c->qty;
            if (it->quantity < 0) it->quantity = 0;
        }
        c = c->next;
    }

    // Create sale record
    Sale *s = create_sale_record(store_name, customer_name, cart, total);
    add_sale_to_list(sales_head, s);
    ensure_data_dir();
    save_sale_to_file(s, "data/sales.txt");
    save_inventory_to_file(*inventory_root_ptr, "data/inventory.txt");

    return total;
}