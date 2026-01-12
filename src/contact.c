#include "contact.h"

#include <stdio.h>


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
    size_t contactCount = contactlist->count;
    for (size_t i = 0; i < contactCount; i++)
    {
        if (!validate_contact(&contactlist->contacts[i])) return 0;
    }
    return 1;
}


int add_contact(ContactList *contactlist, const Contact *contact) {
    if (!contactlist || !validate_contact(contact)) {
        return 0;
    }
    size_t num_contacts = contactlist->count;
    if (num_contacts >= MAX_CONTACTS) {
        return 0;
    }
    contactlist->contacts[num_contacts] = *contact;
    contactlist->count++;
    return 1;
}


void print_contact(const Contact *contact) {
    if (!contact) return;

    printf("Name: %s %s %s\n",
           contact->name.first_name,
           contact->name.middle_name,
           contact->name.last_name);

    printf("Email: %s\n", contact->email);
    printf("Phone: %s\n", contact->phone);

    printf("Address:\n");
    printf("  %s\n", contact->address.street_address1);

    if (contact->address.street_address2[0] != '\0') {
        printf("  %s\n", contact->address.street_address2);
    }

    printf("  %s, %s %s\n",
           contact->address.city,
           contact->address.state,
           contact->address.zip);

    printf("  %s\n", contact->address.country);
}


void print_contactlist(const ContactList *contactlist) {
    if (!contactlist) return;

    for (size_t i = 0; i < contactlist->count; i++) {
        printf("\nContact #%zu\n", i + 1);
        print_contact(&contactlist->contacts[i]);
    }
}
