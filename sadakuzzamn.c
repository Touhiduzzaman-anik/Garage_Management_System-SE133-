int loginUser(struct User *loggedIn) {
    char uname[30], pass[30], hashed[65];
    printf("\n--- PORTAL LOGIN ---\n");
    printf("Username: ");
    scanf("%29s", uname);
    printf("Password: ");
    scanf("%29s", pass);

    hashPassword(pass, hashed);

    struct UserNode *head = loadUsers();
    struct UserNode *curr = head;
    while (curr != NULL) {
        if (strcmp(curr->data.username, uname) == 0 && strcmp(curr->data.passwordHash, hashed) == 0) {
            if (curr->data.isActive == 0) {
                printf("\n[Error] Your account is blocked by Owner!\n");
                freeUsers(head);
                return 0;
            }
            *loggedIn = curr->data;
            freeUsers(head);
            printf("\nLogin Successful! Welcome %s.\n", loggedIn->name);
            return 1;
        }
        curr = curr->next;
    }

    freeUsers(head);
    printf("\n[Error] Wrong username or password!\n");
    return 0;
}