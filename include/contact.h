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


int validate_name(const Name *name);
int validate_address(const Address *address);
int validate_contact(const Contact *contact);
int validate_contactlist(const ContactList *contactlist);


int add_contact(ContactList *contactlist, const Contact *contact);
int contact_field_matches(const Contact *contact, SearchField field, const char *query);
int find_contact(const ContactList *contactlist, SearchField field, const char *query);


void print_contact(const Contact *contact);
void print_contactlist(const ContactList *contactlist);


#endif
