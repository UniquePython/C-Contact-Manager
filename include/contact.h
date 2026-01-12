#ifndef CONTACT_H
#define CONTACT_H

#include <stddef.h>

#define MAX_CONTACTS 100

typedef struct {
    char first_name[50];
    char middle_name[50];
    char last_name[50];
} Name;

typedef struct {
    char street_address1[100];
    char street_address2[100];
    char city[50];
    char state[50];
    char zip[20];
    char country[50];
} Address;

typedef struct {
    Name name;
    Address address;
    char email[254];
    char phone[20];
} Contact;

typedef struct {
    size_t count;
    Contact contacts[MAX_CONTACTS];
} ContactList;

typedef enum {
    SEARCH_FIRST_NAME,
    SEARCH_LAST_NAME,
    SEARCH_EMAIL,
    SEARCH_PHONE,
    SEARCH_CITY,
    SEARCH_STATE,
    SEARCH_COUNTRY
} SearchField;

typedef struct {
    size_t count;
    size_t indices[MAX_CONTACTS];
} SearchResult;

typedef enum {
    CONTACT_OK = 0,            // Success
    CONTACT_ERR_NULL = 1,      // Null pointer passed
    CONTACT_ERR_INVALID = 2,   // Validation failed
    CONTACT_ERR_FULL = 3,      // Contact list full
    CONTACT_ERR_NOT_FOUND = 4, // Contact not found
    CONTACT_ERR_DUPLICATE = 5  // Duplicate contact
} ContactError;

// Validation
int validate_name(const Name *name);
int validate_address(const Address *address);
int validate_contact(const Contact *contact);
int validate_contactlist(const ContactList *contactlist);

// CRUD
ContactError add_contact(ContactList *contactlist, const Contact *contact);
ContactError update_contact(ContactList *list, const Contact *updated);
ContactError delete_contact_by_index(ContactList *list, size_t index);
ContactError delete_contacts_by_field(ContactList *list, SearchField field, const char *query);

// Search
int contact_field_matches(const Contact *contact, SearchField field, const char *query);
SearchResult filter_contacts(const ContactList *contactlist, SearchField field, const char *query);
int contacts_are_same(const Contact *a, const Contact *b);
int contact_exists(const ContactList *contactlist, const Contact *contact);

// Print
void print_contact(const Contact *contact);
void print_contactlist(const ContactList *contactlist);

// Error helper
const char *contact_error_string(ContactError err);

#endif
