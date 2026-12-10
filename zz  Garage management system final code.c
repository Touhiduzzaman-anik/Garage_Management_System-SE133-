#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ==================== STRUCTURES ====================

struct User {
    int id;
    int role;       // 1=Owner, 2=Manager, 3=Mechanic, 4=Customer
    int isActive;   // 1=Active, 0=Blocked
    char name[50];
    char nid[20];
    char username[30];
    char passwordHash[65];
    char phone[20];
    char email[50];
    char address[100];
    char vehicleType[20];
    char vehicleModel[50];
    char vehiclePlate[30];
};

struct UserNode {
    struct User data;
    struct UserNode *next;
};

struct Booking {
    int bookingId;
    int customerId;
    char customerName[50];
    char vehicleType[20];
    char vehicleModel[50];
    char vehiclePlate[30];
    int mechanicId;
    char mechanicName[50];
    int status;     // 1=Pending, 2=Approved, 3=Working, 4=Completed, 5=Cancelled
    char serviceName[50];
    char problem[100];
    float serviceBill;
    float partsBill;
    int isPaid;     // 0=Unpaid, 1=Paid
};

struct BookingNode {
    struct Booking data;
    struct BookingNode *next;
};

struct Part {
    int partId;
    char partName[50];
    float price;
    int stock;
};

struct PartNode {
    struct Part data;
    struct PartNode *next;
};

struct Feedback {
    int bookingId;
    char customerName[50];
    int rating;
    char comment[100];
};

// ==================== SECURITY & VALIDATION FUNCTIONS ====================

void hashPassword(const char *plain, char *outHash) {
    unsigned long h1 = 5381;
    unsigned long h2 = 2166136261u;
    int i;
    for (i = 0; plain[i] != '\0'; i++) {
        h1 = ((h1 << 5) + h1) ^ (unsigned char)plain[i];
        h2 = (h2 ^ (unsigned char)plain[i]) * 16777619u;
    }
    sprintf(outHash, "$GMS$%08lx$%08lx", h1 & 0xFFFFFFFF, h2 & 0xFFFFFFFF);
}

int isOnlyDigits(const char *s) {
    int i;
    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    return 1;
}

int isValidPhone(const char *phone) {
    if (strlen(phone) != 11) return 0;
    if (!isOnlyDigits(phone)) return 0;
    if (phone[0] != '0' || phone[1] != '1') return 0;
    return 1;
}

int isValidNID(const char *nid) {
    int len = (int)strlen(nid);
    if (len != 10 && len != 13 && len != 17) return 0;
    if (!isOnlyDigits(nid)) return 0;
    return 1;
}

int isValidPassword(const char *pass) {
    int hasLetter = 0, hasDigit = 0, i;
    if (strlen(pass) < 6) return 0;
    for (i = 0; pass[i] != '\0'; i++) {
        if (isalpha((unsigned char)pass[i])) hasLetter = 1;
        if (isdigit((unsigned char)pass[i])) hasDigit = 1;
    }
    return (hasLetter == 1 && hasDigit == 1);
}

const char* getRoleText(int role) {
    if (role == 1) return "Owner";
    if (role == 2) return "Manager";
    if (role == 3) return "Mechanic";
    if (role == 4) return "Customer";
    return "Unknown";
}

const char* getStatusText(int status) {
    if (status == 1) return "Pending";
    if (status == 2) return "Approved";
    if (status == 3) return "Working";
    if (status == 4) return "Completed";
    if (status == 5) return "Cancelled";
    return "Unknown";
}

// ==================== FILE & LINKED LIST FUNCTIONS ====================
// Save functions write each linked-list node directly to its text file.

struct UserNode* loadUsers() {
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) return NULL;

    struct UserNode *head = NULL, *tail = NULL;
    struct User u;

    while (fscanf(fp, "%d %d %d %49s %19s %29s %64s %19s %49s %99s %19s %49s %29s",
                  &u.id, &u.role, &u.isActive, u.name, u.nid, u.username,
                  u.passwordHash, u.phone, u.email, u.address,
                  u.vehicleType, u.vehicleModel, u.vehiclePlate) == 13) {
        struct UserNode *node = (struct UserNode*)malloc(sizeof(struct UserNode));
        if (node == NULL) break;
        node->data = u;
        node->next = NULL;

        if (head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    fclose(fp);
    return head;
}
// sadakuzzamn
void saveUsersToFile(struct UserNode *head) {
    FILE *fp = fopen("users.txt", "w");
    if (fp == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    struct UserNode *curr = head;
    while (curr != NULL) {
        fprintf(fp, "%d %d %d %s %s %s %s %s %s %s %s %s %s\n",
                curr->data.id, curr->data.role, curr->data.isActive,
                curr->data.name, curr->data.nid, curr->data.username,
                curr->data.passwordHash, curr->data.phone, curr->data.email,
                curr->data.address, curr->data.vehicleType,
                curr->data.vehicleModel, curr->data.vehiclePlate);
        curr = curr->next;
    }
    fclose(fp);
}

void freeUsers(struct UserNode *head) {
    struct UserNode *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

struct BookingNode* loadBookings() {
    FILE *fp = fopen("bookings.txt", "r");
    if (fp == NULL) return NULL;

    struct BookingNode *head = NULL, *tail = NULL;
    struct Booking b;

    while (fscanf(fp, "%d %d %49s %19s %49s %29s %d %49s %d %49s %99s %f %f %d",
                  &b.bookingId, &b.customerId, b.customerName,
                  b.vehicleType, b.vehicleModel, b.vehiclePlate,
                  &b.mechanicId, b.mechanicName, &b.status,
                  b.serviceName, b.problem, &b.serviceBill,
                  &b.partsBill, &b.isPaid) == 14) {
        struct BookingNode *node = (struct BookingNode*)malloc(sizeof(struct BookingNode));
        if (node == NULL) break;
        node->data = b;
        node->next = NULL;

        if (head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    fclose(fp);
    return head;
}

void saveBookingsToFile(struct BookingNode *head) {
    FILE *fp = fopen("bookings.txt", "w");
    if (fp == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    struct BookingNode *curr = head;
    while (curr != NULL) {
        fprintf(fp, "%d %d %s %s %s %s %d %s %d %s %s %.2f %.2f %d\n",
                curr->data.bookingId, curr->data.customerId,
                curr->data.customerName, curr->data.vehicleType,
                curr->data.vehicleModel, curr->data.vehiclePlate,
                curr->data.mechanicId, curr->data.mechanicName,
                curr->data.status, curr->data.serviceName,
                curr->data.problem, curr->data.serviceBill,
                curr->data.partsBill, curr->data.isPaid);
        curr = curr->next;
    }
    fclose(fp);
}

void freeBookings(struct BookingNode *head) {
    struct BookingNode *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

struct PartNode* loadParts() {
    FILE *fp = fopen("parts.txt", "r");
    if (fp == NULL) return NULL;

    struct PartNode *head = NULL, *tail = NULL;
    struct Part p;

    while (fscanf(fp, "%d %49s %f %d", &p.partId, p.partName, &p.price, &p.stock) == 4) {
        struct PartNode *node = (struct PartNode*)malloc(sizeof(struct PartNode));
        if (node == NULL) break;
        node->data = p;
        node->next = NULL;

        if (head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    fclose(fp);
    return head;
}

void savePartsToFile(struct PartNode *head) {
    FILE *fp = fopen("parts.txt", "w");
    if (fp == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    struct PartNode *curr = head;
    while (curr != NULL) {
        fprintf(fp, "%d %s %.2f %d\n", curr->data.partId,
                curr->data.partName, curr->data.price, curr->data.stock);
        curr = curr->next;
    }
    fclose(fp);
}

void freeParts(struct PartNode *head) {
    struct PartNode *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void setupDefaultData() {
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) {
        fp = fopen("users.txt", "w");
        if (fp != NULL) {
            char h1[65], h2[65], h3[65], h4[65];
            hashPassword("owner123", h1);
            hashPassword("mod123", h2);
            hashPassword("emp123", h3);
            hashPassword("user123", h4);

            fprintf(fp, "101 1 1 Anik_Maruf_Sowrov 1234567890 owner %s 01711111111 owner@diu.edu Ashulia N/A N/A N/A\n", h1);
            fprintf(fp, "102 2 1 Sadakuzzaman_Head 1234567891 mod %s 01722222222 mod@diu.edu Mirpur N/A N/A N/A\n", h2);
            fprintf(fp, "103 3 1 Maruf_Billah_Mech 1234567892 emp1 %s 01733333333 emp1@diu.edu Uttara N/A N/A N/A\n", h3);
            fprintf(fp, "201 4 1 Tanvir_Ahmed 1234567893 user1 %s 01744444444 user1@gmail.com Dhanmondi Car Toyota_Corolla DHAKA-GA-1234\n", h4);
            fclose(fp);
        }
    } else {
        fclose(fp);
    }

    FILE *pfp = fopen("parts.txt", "r");
    if (pfp == NULL) {
        pfp = fopen("parts.txt", "w");
        if (pfp != NULL) {
            fprintf(pfp, "501 Engine_Oil 1500.00 20\n");
            fprintf(pfp, "502 Brake_Pad 1200.00 15\n");
            fprintf(pfp, "503 Air_Filter 600.00 25\n");
            fprintf(pfp, "504 Spark_Plug 900.00 10\n");
            fprintf(pfp, "505 Car_Battery 6500.00 8\n");
            fclose(pfp);
        }
    } else {
        fclose(pfp);
    }
}

void aboutUs() {
    printf("\n=========================================================\n");
    printf("              ABOUT US - GROUP 2 (DIU SWE)\n");
    printf("=========================================================\n");
    printf("Course     : SE133 - Software Development Capstone Project\n");
    printf("Supervisor : MD Shahdat Hosain (MSH)\n");
    printf("---------------------------------------------------------\n");
    printf("1. Touhiduzzaman Anik  | ID: 253-35-091\n");
    printf("2. Sadakuzzaman        | ID: 253-35-508\n");
    printf("3. Maruf Billah        | ID: 253-35-220\n");
    printf("=========================================================\n");
}

// ==================== AUTH & PROFILE FUNCTIONS ====================
//sowrav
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
//sowrav
void registerCustomer() {
    struct User u;
    char pass[30], pass2[30];

    struct UserNode *head = loadUsers();
    int maxId = 200;
    struct UserNode *curr = head;
    while (curr != NULL) {
        if (curr->data.id > maxId) maxId = curr->data.id;
        curr = curr->next;
    }

    u.id = maxId + 1;
    u.role = 4;
    u.isActive = 1;

    printf("\n--- NEW CUSTOMER REGISTRATION ---\n");
    printf("Note: Use underscore (_) instead of space.\n");
    printf("Full Name: ");
    scanf("%49s", u.name);

    while (1) {
        printf("NID (10, 13, or 17 digits): ");
        scanf("%19s", u.nid);
        if (!isValidNID(u.nid)) {
            printf("[Error] NID must be 10, 13, or 17 digits!\n");
            continue;
        }
        int exists = 0;
        curr = head;
        while (curr != NULL) {
            if (strcmp(curr->data.nid, u.nid) == 0) {
                exists = 1;
                break;
            }
            curr = curr->next;
        }
        if (exists) {
            printf("[Error] This NID is already registered!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Username: ");
        scanf("%29s", u.username);
        int exists = 0;
        curr = head;
        while (curr != NULL) {
            if (strcmp(curr->data.username, u.username) == 0) {
                exists = 1;
                break;
            }
            curr = curr->next;
        }
        if (exists) {
            printf("[Error] Username already taken!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Password (min 6, letter + number): ");
        scanf("%29s", pass);
        if (!isValidPassword(pass)) {
            printf("[Error] Password must mix letters and numbers (min 6 chars)!\n");
            continue;
        }
        printf("Confirm Password: ");
        scanf("%29s", pass2);
        if (strcmp(pass, pass2) != 0) {
            printf("[Error] Passwords did not match!\n");
            continue;
        }
        break;
    }
    hashPassword(pass, u.passwordHash);

    while (1) {
        printf("Phone (11 digits, 01...): ");
        scanf("%19s", u.phone);
        if (!isValidPhone(u.phone)) {
            printf("[Error] Phone must be exactly 11 digits starting with 01!\n");
            continue;
        }
        break;
    }

    printf("Email: ");
    scanf("%49s", u.email);
    printf("Address (use _): ");
    scanf("%99s", u.address);

    printf("Vehicle Type (1.Bike  2.Car  3.Truck  4.Microbus): ");
    int vc;
    scanf("%d", &vc);
    if (vc == 1) strcpy(u.vehicleType, "Bike");
    else if (vc == 2) strcpy(u.vehicleType, "Car");
    else if (vc == 3) strcpy(u.vehicleType, "Truck");
    else strcpy(u.vehicleType, "Microbus");

    printf("Vehicle Model (use _): ");
    scanf("%49s", u.vehicleModel);
    printf("License Plate: ");
    scanf("%29s", u.vehiclePlate);

    struct UserNode *newNode = (struct UserNode*)malloc(sizeof(struct UserNode));
    if (newNode != NULL) {
        newNode->data = u;
        newNode->next = head;
        head = newNode;
        saveUsersToFile(head);
        printf("\n[Success] Account Created! Your Customer ID is: %d\n", u.id);
    }
    freeUsers(head);
}

void viewProfile(struct User u) {
    printf("\n================ MY PROFILE ================\n");
    printf("ID            : %d\n", u.id);
    printf("Role          : %s\n", getRoleText(u.role));
    printf("Name          : %s\n", u.name);
    printf("Username      : %s\n", u.username);
    printf("NID           : %s\n", u.nid);
    printf("Phone         : %s\n", u.phone);
    printf("Email         : %s\n", u.email);
    printf("Address       : %s\n", u.address);
    if (u.role == 4) {
        printf("Vehicle       : %s - %s (%s)\n", u.vehicleType, u.vehicleModel, u.vehiclePlate);
    }
    printf("============================================\n");
}

void changePassword(struct User *u) {
    char oldP[30], oldH[65], newP[30], newP2[30], newH[65];
    printf("\n--- CHANGE PASSWORD ---\n");
    printf("Current Password: ");
    scanf("%29s", oldP);
    hashPassword(oldP, oldH);

    if (strcmp(oldH, u->passwordHash) != 0) {
        printf("[Error] Wrong current password!\n");
        return;
    }

    while (1) {
        printf("New Password (min 6, letter + number): ");
        scanf("%29s", newP);
        if (!isValidPassword(newP)) {
            printf("[Error] Must mix letters and numbers (min 6 chars)!\n");
            continue;
        }
        printf("Confirm New Password: ");
        scanf("%29s", newP2);
        if (strcmp(newP, newP2) != 0) {
            printf("[Error] Passwords do not match!\n");
            continue;
        }
        break;
    }

    hashPassword(newP, newH);
    strcpy(u->passwordHash, newH);

    struct UserNode *head = loadUsers();
    struct UserNode *curr = head;
    while (curr != NULL) {
        if (curr->data.id == u->id) {
            strcpy(curr->data.passwordHash, newH);
            break;
        }
        curr = curr->next;
    }
    saveUsersToFile(head);
    freeUsers(head);
    printf("\n[Success] Password updated successfully!\n");
}

void changePhone(struct User *u) {
    char newPhone[20];
    printf("\n--- CHANGE PHONE NUMBER ---\n");
    printf("Current Phone: %s\n", u->phone);

    while (1) {
        printf("New Phone (11 digits, 01...): ");
        scanf("%19s", newPhone);
        if (!isValidPhone(newPhone)) {
            printf("[Error] Must be 11 digits starting with 01!\n");
            continue;
        }
        break;
    }

    strcpy(u->phone, newPhone);

    struct UserNode *head = loadUsers();
    struct UserNode *curr = head;
    while (curr != NULL) {
        if (curr->data.id == u->id) {
            strcpy(curr->data.phone, newPhone);
            break;
        }
        curr = curr->next;
    }
    saveUsersToFile(head);
    freeUsers(head);
    printf("\n[Success] Phone number updated!\n");
}

void updateInfoMenu(struct User *u) {
    int ch;
    while (1) {
        printf("\n--- UPDATE ACCOUNT INFO ---\n");
        printf("1. Change Password\n");
        printf("2. Change Phone Number\n");
        printf("0. Back to Dashboard\n");
        printf("Choice: ");
        scanf("%d", &ch);

        if (ch == 1) changePassword(u);
        else if (ch == 2) changePhone(u);
        else if (ch == 0) break;
        else printf("Invalid choice!\n");
    }
}

// ==================== CUSTOMER MODULE ====================

void viewPackages() {
    printf("\n=============== SERVICE PACKAGES ===============\n");
    printf("1. Foam Wash       -> Bike: 300 | Car: 600  | Truck: 1200\n");
    printf("2. Oil Change      -> Bike: 500 | Car: 1000 | Truck: 2000\n");
    printf("3. Brake Repair    -> Bike: 700 | Car: 1800 | Truck: 3500\n");
    printf("4. Full Engine Fix -> Bike: 1000| Car: 3000 | Truck: 5000\n");
    printf("================================================\n");
}

void bookService(struct User u) {
    struct BookingNode *head = loadBookings();
    int maxId = 1000;
    struct BookingNode *curr = head;
    while (curr != NULL) {
        if (curr->data.bookingId > maxId) maxId = curr->data.bookingId;
        curr = curr->next;
    }

    struct Booking b;
    b.bookingId = maxId + 1;
    b.customerId = u.id;
    strcpy(b.customerName, u.name);
    b.mechanicId = 0;
    strcpy(b.mechanicName, "Not_Assigned");
    b.status = 1;
    b.partsBill = 0.0;
    b.isPaid = 0;

    printf("\nSaved Vehicle: %s - %s (%s)\n", u.vehicleType, u.vehicleModel, u.vehiclePlate);
    printf("1. Use Saved Vehicle   2. Use Another Vehicle\nChoice: ");
    int useSaved;
    scanf("%d", &useSaved);

    if (useSaved == 1) {
        strcpy(b.vehicleType, u.vehicleType);
        strcpy(b.vehicleModel, u.vehicleModel);
        strcpy(b.vehiclePlate, u.vehiclePlate);
    } else {
        printf("Vehicle Type (1.Bike 2.Car 3.Truck 4.Microbus): ");
        int vc;
        scanf("%d", &vc);
        if (vc == 1) strcpy(b.vehicleType, "Bike");
        else if (vc == 2) strcpy(b.vehicleType, "Car");
        else if (vc == 3) strcpy(b.vehicleType, "Truck");
        else strcpy(b.vehicleType, "Microbus");

        printf("Model: ");
        scanf("%49s", b.vehicleModel);
        printf("Plate: ");
        scanf("%29s", b.vehiclePlate);
    }

    viewPackages();
    printf("Select Package (1-4): ");
    int pkg;
    scanf("%d", &pkg);

    if (pkg == 1) {
        strcpy(b.serviceName, "Foam_Wash");
        b.serviceBill = (strcmp(b.vehicleType, "Bike") == 0) ? 300 : (strcmp(b.vehicleType, "Truck") == 0 ? 1200 : 600);
    } else if (pkg == 2) {
        strcpy(b.serviceName, "Oil_Change");
        b.serviceBill = (strcmp(b.vehicleType, "Bike") == 0) ? 500 : (strcmp(b.vehicleType, "Truck") == 0 ? 2000 : 1000);
    } else if (pkg == 3) {
        strcpy(b.serviceName, "Brake_Repair");
        b.serviceBill = (strcmp(b.vehicleType, "Bike") == 0) ? 700 : (strcmp(b.vehicleType, "Truck") == 0 ? 3500 : 1800);
    } else {
        strcpy(b.serviceName, "Full_Engine_Fix");
        b.serviceBill = (strcmp(b.vehicleType, "Bike") == 0) ? 1000 : (strcmp(b.vehicleType, "Truck") == 0 ? 5000 : 3000);
    }

    printf("Short Problem (use _): ");
    scanf("%99s", b.problem);

    struct BookingNode *newNode = (struct BookingNode*)malloc(sizeof(struct BookingNode));
    if (newNode != NULL) {
        newNode->data = b;
        newNode->next = head;
        head = newNode;
        saveBookingsToFile(head);
        printf("\n[Success] Service Booked! Booking ID: %d\n", b.bookingId);
    }
    freeBookings(head);
}

void viewMyBookings(int userId) {
    struct BookingNode *head = loadBookings();
    struct BookingNode *curr = head;
    int found = 0;

    printf("\n--- MY BOOKINGS ---\n");
    while (curr != NULL) {
        if (curr->data.customerId == userId) {
            found = 1;
            printf("ID: %d | %s - %s (%s) | Service: %s\n",
                   curr->data.bookingId, curr->data.vehicleType, curr->data.vehicleModel,
                   curr->data.vehiclePlate, curr->data.serviceName);
            printf("Mechanic: %s | Status: %s | Total: %.2f Tk (%s)\n",
                   curr->data.mechanicName, getStatusText(curr->data.status),
                   curr->data.serviceBill + curr->data.partsBill,
                   curr->data.isPaid ? "PAID" : "UNPAID");
            printf("------------------------------------------------\n");
        }
        curr = curr->next;
    }
    if (!found) printf("No bookings found.\n");
    freeBookings(head);
}
//sadakuzzaman
void saveReceiptTxt(struct Booking b) {
    char filename[50];
    sprintf(filename, "receipt_%d.txt", b.bookingId);
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("[Error] Could not create receipt file!!!!!!\n");
        return;
    }
fprintf(fp, "================= SERVICE RECEIPT =================\n");
fprintf(fp, "Booking ID   : %d\n", b.bookingId);
fprintf(fp, "Customer     : %s\n", b.customerName);
fprintf(fp, "Vehicle      : %s - %s (%s)\n", b.vehicleType, b.vehicleModel, b.vehiclePlate);
fprintf(fp, "Service      : %s\n", b.serviceName);
fprintf(fp, "Problem      : %s\n", b.problem);
fprintf(fp, "Mechanic     : %s\n", b.mechanicName);
fprintf(fp, "Service Bill : %.2f Tk\n", b.serviceBill);
fprintf(fp, "Parts Bill   : %.2f Tk\n", b.partsBill);
fprintf(fp, "Total Paid   : %.2f Tk\n", b.serviceBill + b.partsBill);
fprintf(fp, "Status       : %s\n", getStatusText(b.status));
fprintf(fp, "Payment      : %s\n", b.isPaid ? "PAID" : "UNPAID");
fprintf(fp, "===================================================\n");
 fclose(fp);
    printf("[Info] Receipt saved as '%s'\n", filename);
}

void payBill(int userId) {
    struct BookingNode *head = loadBookings();
    printf("\nEnter Booking ID to Pay: ");
    int id;
    scanf("%d", &id);

    struct BookingNode *curr = head;
    int found = 0;
    while (curr != NULL) {
        if (curr->data.bookingId == id && curr->data.customerId == userId) {
            found = 1;
            if (curr->data.status != 4) {
                printf("[Alert] Service is not completed yet!\n");
            } else if (curr->data.isPaid == 1) {
                printf("[Info] Already paid!\n");
            } else {
                float total = curr->data.serviceBill + curr->data.partsBill;
                printf("Total Bill: %.2f Tk. Press 1 to Pay: ", total);
                int paymentChoice;
                scanf("%d", &paymentChoice);
                if (paymentChoice == 1) {
                    curr->data.isPaid = 1;
                    saveBookingsToFile(head);
                    printf("\n[Success] Payment Done!\n");
                    saveReceiptTxt(curr->data);
                }
            }
            break;
        }
        curr = curr->next;
    }
    if (!found) printf("[Error] Booking ID not found!\n");
    freeBookings(head);
}

void giveFeedback(struct User u) {
    printf("\nEnter Completed Booking ID: ");
    int id;
    scanf("%d", &id);

    struct BookingNode *head = loadBookings();
    struct BookingNode *curr = head;
    int ok = 0;
    while (curr != NULL) {
        if (curr->data.bookingId == id && curr->data.customerId == u.id && curr->data.status == 4) {
            ok = 1;
            break;
        }
        curr = curr->next;
    }
    freeBookings(head);

    if (!ok) {
        printf("[Error] Only your Completed bookings can be rated!\n");
        return;
    }

    int rating;
    char comment[100];
    printf("Rating (1-5): ");
    scanf("%d", &rating);
    if (rating < 1) rating = 1;
    if (rating > 5) rating = 5;
    printf("Short Comment (use _): ");
    scanf("%99s", comment);

    FILE *fp = fopen("feedbacks.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d %s %d %s\n", id, u.name, rating, comment);
        fclose(fp);
        printf("[Thank You] Feedback saved!\n");
    }
}

void customerMenu(struct User u) {
    int ch;
    while (1) {
        printf("\n=== CUSTOMER PORTAL (%s) ===\n", u.name);
        printf("1. View My Profile\n");
        printf("2. Update Info (Password / Phone)\n");
        printf("3. View Service Packages\n");
        printf("4. Book a Service\n");
        printf("5. View My Bookings\n");
        printf("6. Pay Service Bill (.txt Receipt)\n");
        printf("7. Give Feedback\n");
        printf("0. Logout\nChoice: ");
        scanf("%d", &ch);

        if (ch == 1) viewProfile(u);
        else if (ch == 2) updateInfoMenu(&u);
        else if (ch == 3) viewPackages();
        else if (ch == 4) bookService(u);
        else if (ch == 5) viewMyBookings(u.id);
        else if (ch == 6) payBill(u.id);
        else if (ch == 7) giveFeedback(u);
        else if (ch == 0) break;
        else printf("Invalid choice!\n");
    }
}

// ==================== EMPLOYEE / MECHANIC MODULE ====================

void viewMyJobs(int mechId) {
    struct BookingNode *head = loadBookings();
    struct BookingNode *curr = head;
    int found = 0;

    printf("\n--- MY ASSIGNED JOBS ---\n");
    while (curr != NULL) {
        if (curr->data.mechanicId == mechId) {
            found = 1;
            printf("ID: %d | Customer: %s | %s (%s)\n",
                   curr->data.bookingId, curr->data.customerName,
                   curr->data.vehicleModel, curr->data.vehiclePlate);
            printf("Service: %s | Problem: %s | Status: %s\n",
                   curr->data.serviceName, curr->data.problem, getStatusText(curr->data.status));
            printf("------------------------------------------------\n");
        }
        curr = curr->next;
    }
    if (!found) printf("No jobs assigned.\n");
    freeBookings(head);
}

void updateJobStatus(int mechId) {
    struct BookingNode *head = loadBookings();
    printf("\nEnter Assigned Booking ID: ");
    int id;
    scanf("%d", &id);

    struct BookingNode *curr = head;
    int found = 0;
    while (curr != NULL) {
        if (curr->data.bookingId == id && curr->data.mechanicId == mechId) {
            found = 1;
            printf("New Status (3 = Working, 4 = Completed): ");
            int st;
            scanf("%d", &st);
            if (st == 3 || st == 4) {
                curr->data.status = st;
                saveBookingsToFile(head);
                printf("[Success] Status updated!\n");
            } else {
                printf("[Error] Invalid status!\n");
            }
            break;
        }
        curr = curr->next;
    }
    if (!found) printf("[Error] Job not found under your ID!\n");
    freeBookings(head);
}

void addPartsToJob(int mechId) {
    struct PartNode *pHead = loadParts();
    struct PartNode *pCurr = pHead;
    printf("\n--- AVAILABLE PARTS ---\n");
    while (pCurr != NULL) {
        printf("ID: %d | %s | %.2f Tk | Stock: %d\n",
               pCurr->data.partId, pCurr->data.partName, pCurr->data.price, pCurr->data.stock);
        pCurr = pCurr->next;
    }

    printf("\nBooking ID: ");
    int bkId;
    scanf("%d", &bkId);
    printf("Part ID: ");
    int pId;
    scanf("%d", &pId);
    printf("Quantity: ");
    int qty;
    scanf("%d", &qty);

    float cost = 0;
    int partOk = 0;
    pCurr = pHead;
    while (pCurr != NULL) {
        if (pCurr->data.partId == pId && pCurr->data.stock >= qty && qty > 0) {
            pCurr->data.stock -= qty;
            cost = pCurr->data.price * qty;
            partOk = 1;
            break;
        }
        pCurr = pCurr->next;
    }

    if (partOk) {
        struct BookingNode *bHead = loadBookings();
        struct BookingNode *bCurr = bHead;
        int jobOk = 0;
        while (bCurr != NULL) {
            if (bCurr->data.bookingId == bkId && bCurr->data.mechanicId == mechId) {
                bCurr->data.partsBill += cost;
                jobOk = 1;
                break;
            }
            bCurr = bCurr->next;
        }
        if (jobOk) {
            savePartsToFile(pHead);
            saveBookingsToFile(bHead);
            printf("[Success] %.2f Tk added to Booking %d!\n", cost, bkId);
        } else {
            printf("[Error] Booking not assigned to you!\n");
        }
        freeBookings(bHead);
    } else {
        printf("[Error] Invalid part or low stock!\n");
    }
    freeParts(pHead);
}

void employeeMenu(struct User u) {
    int ch;
    while (1) {
        printf("\n=== MECHANIC PORTAL (%s) ===\n", u.name);
        printf("1. View My Profile\n");
        printf("2. Update Info (Password / Phone)\n");
        printf("3. View My Assigned Jobs\n");
        printf("4. Update Job Status\n");
        printf("5. Add Used Spare Parts\n");
        printf("0. Logout\nChoice: ");
        scanf("%d", &ch);

        if (ch == 1) viewProfile(u);
        else if (ch == 2) updateInfoMenu(&u);
        else if (ch == 3) viewMyJobs(u.id);
        else if (ch == 4) updateJobStatus(u.id);
        else if (ch == 5) addPartsToJob(u.id);
        else if (ch == 0) break;
        else printf("Invalid choice!\n");
    }
}

// ==================== MANAGER & OWNER MODULES ====================

void viewAllBookings() {
    struct BookingNode *head = loadBookings();
    struct BookingNode *curr = head;
    printf("\n--- ALL BOOKINGS ---\n");
    while (curr != NULL) {
        printf("ID: %d | Customer: %s | %s (%s) | Mech: %s | Status: %s | Bill: %.2f\n",
               curr->data.bookingId, curr->data.customerName, curr->data.vehicleType,
               curr->data.vehiclePlate, curr->data.mechanicName,
               getStatusText(curr->data.status), curr->data.serviceBill + curr->data.partsBill);
        curr = curr->next;
    }
    freeBookings(head);
}

void approveAndAssign() {
    struct UserNode *uHead = loadUsers();
    struct UserNode *uCurr = uHead;
    printf("\n--- MECHANICS ---\n");
    while (uCurr != NULL) {
        if (uCurr->data.role == 3 && uCurr->data.isActive == 1) {
            printf("ID: %d | Name: %s\n", uCurr->data.id, uCurr->data.name);
        }
        uCurr = uCurr->next;
    }

    printf("\nBooking ID to Approve: ");
    int bkId;
    scanf("%d", &bkId);
    printf("Mechanic ID to Assign: ");
    int mId;
    scanf("%d", &mId);

    char mName[50] = "";
    uCurr = uHead;
    while (uCurr != NULL) {
        if (uCurr->data.id == mId && uCurr->data.role == 3) {
            strcpy(mName, uCurr->data.name);
            break;
        }
        uCurr = uCurr->next;
    }
    freeUsers(uHead);

    if (strlen(mName) == 0) {
        printf("[Error] Invalid Mechanic ID!\n");
        return;
    }

    struct BookingNode *bHead = loadBookings();
    struct BookingNode *bCurr = bHead;
    int found = 0;
    while (bCurr != NULL) {
        if (bCurr->data.bookingId == bkId) {
            bCurr->data.status = 2;
            bCurr->data.mechanicId = mId;
            strcpy(bCurr->data.mechanicName, mName);
            found = 1;
            break;
        }
        bCurr = bCurr->next;
    }
    if (found) {
        saveBookingsToFile(bHead);
        printf("[Success] Booking %d assigned to %s!\n", bkId, mName);
    } else {
        printf("[Error] Booking ID not found!\n");
    }
    freeBookings(bHead);
}

void manageInventory() {
    struct PartNode *head = loadParts();
    printf("\n1. View Parts  2. Add Part  3. Restock\nChoice: ");
    int ch;
    scanf("%d", &ch);

    if (ch == 1) {
        struct PartNode *curr = head;
        while (curr != NULL) {
            printf("ID: %d | %s | %.2f Tk | Stock: %d\n",
                   curr->data.partId, curr->data.partName, curr->data.price, curr->data.stock);
            curr = curr->next;
        }
    } else if (ch == 2) {
        struct Part p;
        printf("Part ID: ");
        scanf("%d", &p.partId);
        printf("Name (use _): ");
        scanf("%49s", p.partName);
        printf("Price: ");
        scanf("%f", &p.price);
        printf("Stock: ");
        scanf("%d", &p.stock);

        struct PartNode *node = (struct PartNode*)malloc(sizeof(struct PartNode));
        if (node != NULL) {
            node->data = p;
            node->next = head;
            head = node;
            savePartsToFile(head);
            printf("[Success] Part added!\n");
        }
    } else if (ch == 3) {
        printf("Part ID: ");
        int id;
        scanf("%d", &id);
        printf("Add Quantity: ");
        int q;
        scanf("%d", &q);
        struct PartNode *curr = head;
        while (curr != NULL) {
            if (curr->data.partId == id) {
                curr->data.stock += q;
                savePartsToFile(head);
                printf("[Success] Stock updated!\n");
                break;
            }
            curr = curr->next;
        }
    }
    freeParts(head);
}

void managerMenu(struct User u) {
    int ch;
    while (1) {
        printf("\n=== MANAGER PORTAL (%s) ===\n", u.name);
        printf("1. View My Profile\n");
        printf("2. Update Info (Password / Phone)\n");
        printf("3. View All Bookings\n");
        printf("4. Approve Booking & Assign Mechanic\n");
        printf("5. Manage Spare Parts Inventory\n");
        printf("0. Logout\nChoice: ");
        scanf("%d", &ch);

        if (ch == 1) viewProfile(u);
        else if (ch == 2) updateInfoMenu(&u);
        else if (ch == 3) viewAllBookings();
        else if (ch == 4) approveAndAssign();
        else if (ch == 5) manageInventory();
        else if (ch == 0) break;
        else printf("Invalid choice!\n");
    }
}

void hireStaff() {
    struct User u;
    char pass[30];
    struct UserNode *head = loadUsers();
    int maxId = 100;
    struct UserNode *curr = head;
    while (curr != NULL) {
        if (curr->data.id < 200 && curr->data.id > maxId) maxId = curr->data.id;
        curr = curr->next;
    }

    printf("\nRole (2 = Manager, 3 = Mechanic): ");
    scanf("%d", &u.role);
    if (u.role != 2 && u.role != 3) {
        printf("[Error] Invalid role!\n");
        freeUsers(head);
        return;
    }

    u.id = maxId + 1;
    u.isActive = 1;
    strcpy(u.vehicleType, "N/A");
    strcpy(u.vehicleModel, "N/A");
    strcpy(u.vehiclePlate, "N/A");

    printf("Name (use _): ");
    scanf("%49s", u.name);
    printf("NID (10/13/17): ");
    scanf("%19s", u.nid);
    printf("Username: ");
    scanf("%29s", u.username);
    printf("Password (letter+number): ");
    scanf("%29s", pass);
    hashPassword(pass, u.passwordHash);
    printf("Phone (11 digits): ");
    scanf("%19s", u.phone);
    printf("Email: ");
    scanf("%49s", u.email);
    printf("Address: ");
    scanf("%99s", u.address);

    struct UserNode *node = (struct UserNode*)malloc(sizeof(struct UserNode));
    if (node != NULL) {
        node->data = u;
        node->next = head;
        head = node;
        saveUsersToFile(head);
        printf("[Success] Staff added! ID: %d\n", u.id);
    }
    freeUsers(head);
}

void viewUsersByRole(int targetRole) {
    struct UserNode *head = loadUsers();
    struct UserNode *curr = head;
    int found = 0;

    if (targetRole == 2) printf("\n================ ALL MANAGERS ================\n");
    else if (targetRole == 3) printf("\n================ ALL MECHANICS ================\n");
    else if (targetRole == 4) printf("\n================ ALL CUSTOMERS ================\n");

    while (curr != NULL) {
        if (curr->data.role == targetRole) {
            found = 1;
            printf("ID: %d | Name: %s | Phone: %s | NID: %s | Status: %s\n",
                   curr->data.id, curr->data.name, curr->data.phone,
                   curr->data.nid, curr->data.isActive ? "Active" : "Blocked");
            if (targetRole == 4) {
                printf("   -> Vehicle: %s - %s (%s) | Address: %s\n",
                       curr->data.vehicleType, curr->data.vehicleModel,
                       curr->data.vehiclePlate, curr->data.address);
            }
            printf("------------------------------------------------\n");
        }
        curr = curr->next;
    }

    if (!found) printf("No records found!\n");
    freeUsers(head);
}

void blockUnblockUser() {
    struct UserNode *head = loadUsers();
    struct UserNode *curr = head;
    printf("\n--- ALL USERS ---\n");
    while (curr != NULL) {
        printf("ID: %d | %s | %s | %s\n", curr->data.id, curr->data.name,
               getRoleText(curr->data.role), curr->data.isActive ? "Active" : "Blocked");
        curr = curr->next;
    }

    printf("\nEnter User ID to Block/Unblock (0 to cancel): ");
    int id;
    scanf("%d", &id);
    if (id != 0) {
        curr = head;
        while (curr != NULL) {
            if (curr->data.id == id && curr->data.role != 1) {
                curr->data.isActive = !curr->data.isActive;
                saveUsersToFile(head);
                printf("[Success] Status changed!\n");
                break;
            }
            curr = curr->next;
        }
    }
    freeUsers(head);
}

void viewIncomeReport() {
    struct BookingNode *head = loadBookings();
    struct BookingNode *curr = head;
    float paid = 0, unpaid = 0;
    int total = 0, done = 0;

    while (curr != NULL) {
        total++;
        float bill = curr->data.serviceBill + curr->data.partsBill;
        if (curr->data.status == 4) done++;
        if (curr->data.isPaid) paid += bill;
        else if (curr->data.status != 5) unpaid += bill;
        curr = curr->next;
    }

    printf("\n=== FINANCIAL REPORT ===\n");
    printf("Total Bookings : %d\n", total);
    printf("Completed Jobs : %d\n", done);
    printf("Collected Cash : %.2f Tk\n", paid);
    printf("Pending Due    : %.2f Tk\n", unpaid);
    printf("========================\n");
    freeBookings(head);
}

void ownerMenu(struct User u) {
    int ch;
    while (1) {
        printf("\n=== OWNER / SUPER ADMIN (%s) ===\n", u.name);
        printf("1. View My Profile\n");
        printf("2. Update Info (Password / Phone)\n");
        printf("3. Hire New Manager / Mechanic\n");
        printf("4. View All Managers\n");
        printf("5. View All Mechanics\n");
        printf("6. View All Customers (Users)\n");
        printf("7. Block / Unblock User\n");
        printf("8. View Financial Report\n");
        printf("9. View All Bookings\n");
        printf("0. Logout\nChoice: ");
        scanf("%d", &ch);

        if (ch == 1) viewProfile(u);
        else if (ch == 2) updateInfoMenu(&u);
        else if (ch == 3) hireStaff();
        else if (ch == 4) viewUsersByRole(2);
        else if (ch == 5) viewUsersByRole(3);
        else if (ch == 6) viewUsersByRole(4);
        else if (ch == 7) blockUnblockUser();
        else if (ch == 8) viewIncomeReport();
        else if (ch == 9) viewAllBookings();
        else if (ch == 0) break;
        else printf("Invalid choice!\n");
    }
}

void developerMenu() {
    char key[30];
    printf("\nEnter Developer Key: ");
    scanf("%29s", key);
    if (strcmp(key, "DEV2026") != 0) {
        printf("[Alert] Wrong Key!\n");
        return;
    }

    printf("\n1. View Raw User Hashes  2. Factory Reset All .txt Files\nChoice: ");
    int ch;
    scanf("%d", &ch);
    if (ch == 1) {
        struct UserNode *head = loadUsers();
        struct UserNode *curr = head;
        while (curr != NULL) {
            printf("ID: %d | User: %s | Hash: %s\n", curr->data.id, curr->data.username, curr->data.passwordHash);
            curr = curr->next;
        }
        freeUsers(head);
    } else if (ch == 2) {
        remove("users.txt");
        remove("bookings.txt");
        remove("parts.txt");
        remove("feedbacks.txt");
        setupDefaultData();
        printf("[Success] System Reset Done!\n");
    }
}

// ==================== MAIN FUNCTION ====================

int main() {
    setupDefaultData();
    int choice;
    struct User currentUser;

    while (1) {
        printf("\n========================================\n");
        printf("    ONLINE GARAGE MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf("1. Login to Portal\n");
        printf("2. Create Customer Account\n");
        printf("3. View Service Packages (Guest)\n");
        printf("4. About Us (Group 2)\n");
        printf("0. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (loginUser(&currentUser) == 1) {
                if (currentUser.role == 1) ownerMenu(currentUser);
                else if (currentUser.role == 2) managerMenu(currentUser);
                else if (currentUser.role == 3) employeeMenu(currentUser);
                else if (currentUser.role == 4) customerMenu(currentUser);
            }
        } else if (choice == 2) {
            registerCustomer();
        } else if (choice == 3) {
            viewPackages();
        } else if (choice == 4) {
            aboutUs();
        } else if (choice == 9999) {
            developerMenu();
        } else if (choice == 0) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
