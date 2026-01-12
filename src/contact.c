#include "contact.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h> // for ssize_t

// ------------------ Error Strings ------------------
const char *contact_error_string(ContactError err) {
    switch (err) {
        case CONTACT_OK: return "Success";
        case CONTACT_ERR_NULL: return "Null pointer passed";
        case CONTACT_ERR_INVALID: return "Invalid data";
        case CONTACT_ERR_FULL: return "Contact list full";
        case CONTACT_ERR_NOT_FOUND: return "Contact not found";
        case CONTACT_ERR_DUPLICATE: return "Duplicate contact";
        default: return "Unknown error";
    }
}

// ------------------ Case-insensitive compare ------------------
static int str_icmp(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

// ------------------ Validation ------------------
int validate_name(const Name *name) {
    if (!name) return 0;
    if (name->first_name[0] == '\0') return 0;
    if (name->last_name[0] == '\0') return 0;
    return 1;
}

int validate_address(const Address *address) {
    if (!address) return 0;
    if (address->street_address1[0] == '\0') return 0;
    if (address->city[0] == '\0') return 0;
    if (address->state[0] == '\0') return 0;
    if (address->zip[0] == '\0') return 0;
    if (address->country[0] == '\0') return 0;
    return 1;
}

int validate_contact(const Contact *contact) {
    if (!contact) return 0;
    if (!validate_name(&contact->name)) return 0;
    if (!validate_address(&contact->address)) return 0;
    if (contact->email[0] == '\0') return 0;
    if (contact->phone[0] == '\0') return 0;
    return 1;
}

int validate_contactlist(const ContactList *contactlist) {
    if (!contactlist) return 0;
    for (size_t i = 0; i < contactlist->count; i++) {
        if (!validate_contact(&contactlist->contacts[i])) return 0;
    }
    return 1;
}

// ------------------ CRUD ------------------
ContactError add_contact(ContactList *contactlist, const Contact *contact) {
    if (!contactlist || !contact) return CONTACT_ERR_NULL;
    if (!validate_contact(contact)) return CONTACT_ERR_INVALID;
    if (contactlist->count >= MAX_CONTACTS) return CONTACT_ERR_FULL;
    if (contact_exists(contactlist, contact)) return CONTACT_ERR_DUPLICATE;

    contactlist->contacts[contactlist->count++] = *contact;
    return CONTACT_OK;
}

ContactError update_contact(ContactList *list, const Contact *updated) {
    if (!list || !updated) return CONTACT_ERR_NULL;
    if (!validate_contact(updated)) return CONTACT_ERR_INVALID;

    for (size_t i = 0; i < list->count; i++) {
        if (contacts_are_same(&list->contacts[i], updated)) {
            list->contacts[i] = *updated;
            return CONTACT_OK;
        }
    }
    return CONTACT_ERR_NOT_FOUND;
}

ContactError delete_contact_by_index(ContactList *list, size_t index) {
    if (!list) return CONTACT_ERR_NULL;
    if (index >= list->count) return CONTACT_ERR_NOT_FOUND;

    for (size_t i = index; i < list->count - 1; i++) {
        list->contacts[i] = list->contacts[i + 1];
    }
    list->count--;
    return CONTACT_OK;
}

ContactError delete_contacts_by_field(ContactList *list, SearchField field, const char *query) {
    if (!list || !query) return CONTACT_ERR_NULL;

    SearchResult result = filter_contacts(list, field, query);
    if (result.count == 0) return CONTACT_ERR_NOT_FOUND;

    for (ssize_t i = result.count - 1; i >= 0; i--) {
        delete_contact_by_index(list, result.indices[i]);
    }
    return CONTACT_OK;
}

// ------------------ Search ------------------
int contact_field_matches(const Contact *contact, SearchField field, const char *query) {
    if (!contact || !query) return 0;

    switch (field) {
        case SEARCH_FIRST_NAME:
            return str_icmp(contact->name.first_name, query);
        case SEARCH_LAST_NAME:
            return str_icmp(contact->name.last_name, query);
        case SEARCH_EMAIL:
            return str_icmp(contact->email, query);
        case SEARCH_PHONE:
            return str_icmp(contact->phone, query);
        case SEARCH_CITY:
            return str_icmp(contact->address.city, query);
        case SEARCH_STATE:
            return str_icmp(contact->address.state, query);
        case SEARCH_COUNTRY:
            return str_icmp(contact->address.country, query);
        default:
            return 0;
    }
}

SearchResult filter_contacts(const ContactList *contactlist, SearchField field, const char *query) {
    SearchResult result = {0};
    if (!contactlist || !query) return result;

    for (size_t i = 0; i < contactlist->count; i++) {
        if (contact_field_matches(&contactlist->contacts[i], field, query)) {
            result.indices[result.count++] = i;
        }
    }
    return result;
}

int contacts_are_same(const Contact *a, const Contact *b) {
    if (!a || !b) return 0;
    if (a->email[0] != '\0' && b->email[0] != '\0' && str_icmp(a->email, b->email)) return 1;
    if (a->phone[0] != '\0' && b->phone[0] != '\0' && str_icmp(a->phone, b->phone)) return 1;
    return 0;
}

int contact_exists(const ContactList *contactlist, const Contact *contact) {
    if (!contactlist || !contact) return 0;
    for (size_t i = 0; i < contactlist->count; i++) {
        if (contacts_are_same(&contactlist->contacts[i], contact)) return 1;
    }
    return 0;
}

// ------------------ Print ------------------
void print_contact(const Contact *contact) {
    if (!contact) return;

    printf("Name: %s %s %s\n", contact->name.first_name, contact->name.middle_name, contact->name.last_name);
    printf("Email: %s\n", contact->email);
    printf("Phone: %s\n", contact->phone);
    printf("Address:\n");
    printf("  %s\n", contact->address.street_address1);
    if (contact->address.street_address2[0] != '\0')
        printf("  %s\n", contact->address.street_address2);
    printf("  %s, %s %s\n", contact->address.city, contact->address.state, contact->address.zip);
    printf("  %s\n", contact->address.country);
}

void print_contactlist(const ContactList *contactlist) {
    if (!contactlist) return;
    for (size_t i = 0; i < contactlist->count; i++) {
        printf("\nContact #%zu\n", i + 1);
        print_contact(&contactlist->contacts[i]);
    }
}
