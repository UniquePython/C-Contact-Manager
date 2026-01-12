#include <stdio.h>
#include "contact.h"


int main() {
    Contact ananyo = {
        { "Ananyo", "", "Bhattacharya" },
        {
            "DD-249, DEVALAY, Street 277,", 
            "AA-I, Newtown", 
            "Kolkata",
            "West Bengal",
            "700156",
            "India"
        },
        "ananyobhattacharya10@gmail.com",
        "+910000000000"
    };
    Contact debjani = {
        { "debjani", "", "Bhattacharya" },
        {
            "DD-249, DEVALAY, Street 277,", 
            "AA-I, Newtown", 
            "Kolkata",
            "West Bengal",
            "700156",
            "India"
        },
        "debjani.b.bhattacharya10@gmail.com",
        "+918444852350"
    };
    ContactList contactlist = { 0 };
    add_contact(&contactlist, &ananyo);
    add_contact(&contactlist, &debjani);
    print_contactlist(&contactlist);

    int idx = find_contact(&contactlist, SEARCH_FIRST_NAME, "debjani");
    printf("%d", idx);
    return 0;
}
