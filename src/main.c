#include <stdio.h>
#include <string.h>
#include "contact.h"

void print_menu() {
    printf("\n=== Contact Manager ===\n");
    printf("1. Add Contact\n");
    printf("2. Update Contact\n");
    printf("3. Delete Contact by Index\n");
    printf("4. Delete Contacts by Field\n");
    printf("5. Search Contacts\n");
    printf("6. List All Contacts\n");
    printf("0. Exit\n");
    printf("=====================\n");
    printf("Enter choice: ");
}

void read_string(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin)) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    }
}

Contact read_contact() {
    Contact c;
    memset(&c, 0, sizeof(Contact));

    read_string("First Name: ", c.name.first_name, sizeof(c.name.first_name));
    read_string("Middle Name: ", c.name.middle_name, sizeof(c.name.middle_name));
    read_string("Last Name: ", c.name.last_name, sizeof(c.name.last_name));

    read_string("Email: ", c.email, sizeof(c.email));
    read_string("Phone: ", c.phone, sizeof(c.phone));

    read_string("Street Address 1: ", c.address.street_address1, sizeof(c.address.street_address1));
    read_string("Street Address 2: ", c.address.street_address2, sizeof(c.address.street_address2));
    read_string("City: ", c.address.city, sizeof(c.address.city));
    read_string("State: ", c.address.state, sizeof(c.address.state));
    read_string("Zip: ", c.address.zip, sizeof(c.address.zip));
    read_string("Country: ", c.address.country, sizeof(c.address.country));

    return c;
}

SearchField choose_search_field() {
    int choice;
    printf("Search by:\n");
    printf("1. First Name\n2. Last Name\n3. Email\n4. Phone\n5. City\n6. State\n7. Country\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar(); // consume newline

    switch(choice) {
        case 1: return SEARCH_FIRST_NAME;
        case 2: return SEARCH_LAST_NAME;
        case 3: return SEARCH_EMAIL;
        case 4: return SEARCH_PHONE;
        case 5: return SEARCH_CITY;
        case 6: return SEARCH_STATE;
        case 7: return SEARCH_COUNTRY;
        default: return SEARCH_FIRST_NAME;
    }
}

int main() {
    ContactList list = {0};
    int running = 1;

    while (running) {
        print_menu();
        int choice;
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1: {
                printf("\n--- Add Contact ---\n");
                Contact c = read_contact();
                ContactError err = add_contact(&list, &c);
                printf("Add Contact: %s\n", contact_error_string(err));
                break;
            }
            case 2: {
                printf("\n--- Update Contact ---\n");
                printf("Enter Email or Phone of contact to update: ");
                char query[255];
                fgets(query, sizeof(query), stdin);
                size_t len = strlen(query);
                if (len > 0 && query[len-1] == '\n') query[len-1] = '\0';

                SearchField field = (strchr(query, '@') ? SEARCH_EMAIL : SEARCH_PHONE);
                SearchResult result = filter_contacts(&list, field, query);

                if (result.count == 0) {
                    printf("Contact not found.\n");
                    break;
                }

                printf("Enter new data:\n");
                Contact updated = read_contact();
                // Make sure we keep original email/phone if unchanged
                if (updated.email[0] == '\0') strcpy(updated.email, query);
                if (updated.phone[0] == '\0') strcpy(updated.phone, query);

                ContactError err = update_contact(&list, &updated);
                printf("Update Contact: %s\n", contact_error_string(err));
                break;
            }
            case 3: {
                printf("\n--- Delete Contact by Index ---\n");
                printf("Enter contact index (starting from 1): ");
                size_t index;
                scanf("%zu", &index);
                getchar();
                ContactError err = delete_contact_by_index(&list, index - 1);
                printf("Delete Contact: %s\n", contact_error_string(err));
                break;
            }
            case 4: {
                printf("\n--- Delete Contacts by Field ---\n");
                SearchField field = choose_search_field();
                char query[255];
                read_string("Enter search query: ", query, sizeof(query));
                ContactError err = delete_contacts_by_field(&list, field, query);
                printf("Delete Contacts: %s\n", contact_error_string(err));
                break;
            }
            case 5: {
                printf("\n--- Search Contacts ---\n");
                SearchField field = choose_search_field();
                char query[255];
                read_string("Enter search query: ", query, sizeof(query));
                SearchResult result = filter_contacts(&list, field, query);
                if (result.count == 0) {
                    printf("No contacts found.\n");
                } else {
                    printf("Found %zu contacts:\n", result.count);
                    for (size_t i = 0; i < result.count; i++) {
                        printf("\nContact #%zu\n", result.indices[i] + 1);
                        print_contact(&list.contacts[result.indices[i]]);
                    }
                }
                break;
            }
            case 6: {
                printf("\n--- All Contacts ---\n");
                if (list.count == 0) {
                    printf("No contacts in list.\n");
                } else {
                    print_contactlist(&list);
                }
                break;
            }
            case 0:
                running = 0;
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
