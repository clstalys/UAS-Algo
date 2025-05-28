#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <time.h>

#define TICKET_PRICE 50000

struct UserNode
{
    char email[50];
    char username[20];
    char password[7]; // 6 karakter + '\0'
    int points;
    int balance;
    struct UserNode *next;
};

typedef struct Bioskop
{
    char bioskopName[50];
    char bioskopAddress[100];
    char bioskopMall[50];
    char numberPhone[20];
    struct Bioskop *next, *prev;
} Bioskop;

struct Film
{
    int filmID;
    char filmTitle[100];
    char genre[100];
    int tahun;
    float rating;
    char batasUmur[10];
    int durasi;
    struct Film *next, *prev;
};

typedef struct 
{
    char username[30];
    char bioskop[50];
    char film[50];
    char jam[20];
    char tanggal[15];
    char kursi[10];
    int totalHarga;
} Transaksi;

typedef struct 
{
    Transaksi data[20];  
    int top;
} HistoryStack;

int isEmpty(HistoryStack *s) 
{
    return s->top == -1;
}

typedef struct 
{
    int balance;
    int *promoQueue;
    int promoFront;
    int promoRear;
    int promoIDCounter;
    int maxPromoQuota;
} AppState;

void getTodayDate(char *buffer) 
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%02d-%02d-%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

// function untuk int main; menu 1: SignUp & File Processing akun.txt
void signup(struct UserNode **head);
void saveUsers(struct UserNode *head);
struct UserNode *loadUser()
{
    FILE *fp = fopen("akun.txt", "r");
    if (fp == NULL)
    {
        return NULL;
    }

    struct UserNode *head = NULL;
    char email[50], username[20], password[7];
    int points, balance;

    while (fscanf(fp, "%49[^#]#%19[^#]#%6[^#]#%d#%d\n", email, username, password, &points, &balance) != EOF)
    {
        struct UserNode *newUserNode = (struct UserNode *)malloc(sizeof(struct UserNode));
        if (newUserNode == NULL)
        {
            printf("Memory allocation failed.\n");
            fclose(fp);
            return head;
        }

        strcpy(newUserNode->email, email);
        strcpy(newUserNode->username, username);
        strcpy(newUserNode->password, password);
        newUserNode->points = points;
        newUserNode->balance = balance;
        newUserNode->next = head;
        head = newUserNode;
    }
    fclose(fp);
    return head;
}

// function untuk main menu; main menu 1: Manajemen Akun (edit, lihat dan hapus akun)
void deleteAccount(struct UserNode **head, struct UserNode *currentUser);
void editAccount(struct UserNode *currentUser, struct UserNode *head);
void seeAccount(struct UserNode *currentUser);

// function untuk main menu; main menu 2: Bioskop & File Processing bioskop.txt
Bioskop *loadTheaters()
{
    FILE *fp = fopen("bioskop.txt", "r");
    if (fp == NULL)
    {
        printf("Error: Could not open bioskop.txt\n");
        return NULL;
    }
    struct Bioskop *head = NULL, *tail = NULL;
    char line[250];
    while (fgets(line, sizeof(line), fp))
    {
        struct Bioskop *newNode = (struct Bioskop *)malloc(sizeof(struct Bioskop));
        if (newNode == NULL)
        {
            printf("Memory allocation failed.\n");
            fclose(fp);
            return head;
        }

        sscanf(line, "%49[^#]#%49[^#]#%99[^#]#%19[^\n]", newNode->bioskopName, 
                                                         newNode->bioskopMall,
                                                         newNode->bioskopAddress, 
                                                         newNode->numberPhone);
        newNode->next = NULL;

        if (head == NULL) {
            newNode->prev = NULL;
            head = tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }
    fclose(fp);
    return head;
}
void freeTheaterList(struct Bioskop *head);
void displayTheaters(Bioskop *head);
Bioskop *selectTheater(Bioskop *head);

// function untuk main menu; main menu 3: Film yang sedang tayang & File Processing listFilm.txt
struct Film *buatNode(int filmID, char *filmTitle, char *genre, int tahun, float rating, char *batasUmur, int durasi);
struct Film *loadFilm()
{
    FILE *file = fopen("listFilm.txt", "r");
    if (file == NULL)
    {
        printf("Error: Could not open listFilm.txt\n");
        return NULL;
    }

    char line[250];
    struct Film *head = NULL, *tail = NULL;
    int filmID_counter = 1;

    while (fgets(line, sizeof(line), file))
    {
        char filmTitle[100], genre[100], batasUmur[10];
        int tahun, durasi;
        float rating;

        sscanf(line, "%[^#]#%[^#]#%d#%f#%[^#]#%d", filmTitle, genre, &tahun, &rating, batasUmur, &durasi);
        struct Film *nodeBaru = buatNode(filmID_counter++, filmTitle, genre, tahun, rating, batasUmur, durasi);

        if (head == NULL)
        {
            head = nodeBaru;
            tail = nodeBaru;
        }
        else
        {
            tail->next = nodeBaru;
            nodeBaru->prev = tail;
            tail = nodeBaru;
        }
    }
    fclose(file);
    return head;
}
void freeFilmList(struct Film *head);
void tampilkanSemuaFilm(struct Film *head);
struct Film *selectFilm(struct Film *head);

// function untuk main menu; main menu 4: Membeli tiket (Memilih jam, tempat duduk dan metode pembayaran)
void selectShowtime(char *chosenTime)
{
    int choice;
    const char *showtimes[] = {"10:00", "13:00", "16:00", "19:00", "22:00"};

    printf("\nAvailable showtimes:\n");
    for (int i = 0; i < 5; i++)
        printf("%d. %s\n", i + 1, showtimes[i]);

    printf("Choose a showtime (1-5): ");
    scanf("%d", &choice);

    if (choice >= 1 && choice <= 5) {
        strcpy(chosenTime, showtimes[choice - 1]);
        printf("You selected showtime %s\n", chosenTime);
    } else {
        printf("Invalid selection.\n");
        strcpy(chosenTime, "-");
    }
}

void selectSeat(char *seat)
{
    printf("\nPlease choose your seat (example: A1, B2, C3): ");
    scanf("%s", seat);
    printf("You selected seat %s. Price: Rp%d\n", seat, TICKET_PRICE);
}

int selectPaymentMethod()
{
    printf("\nAvailable payment methods:\n");
    printf("1. Dana\n2. GoPay\n3. SAKUKU\n4. Allo Bank\n5. Mandiri Virtual Account\n");
    printf("Choose a payment method: ");
    int method;
    scanf("%d", &method);
    if (method < 1 || method > 5) {
        printf("Invalid choice. Top-up cancelled.\n");
        return -1;
    }
    return method;
}

const char* getPaymentMethodName(int method) 
{
    switch (method) {
        case 1: return "Dana";
        case 2: return "GoPay";
        case 3: return "SAKUKU";
        case 4: return "Allo Bank";
        case 5: return "Mandiri Virtual Account";
        default: return "Unknown";
    }
}

void simulateTimeout(int seconds) 
{
    printf("\nProcessing payment");
    for (int i = 0; i < seconds; i++) {
        printf(".");
        fflush(stdout);
        Sleep(1000);
    }
    printf("\n");
}

int topUpPoints(AppState *state, int method) 
{
    int amount;
    printf("\nYou choose %s\n", getPaymentMethodName(method));
    printf("Enter amount to top up in Rupiah (ex: 50000): ");
    scanf("%d", &amount);

    if (amount <= 0) {
        printf("Invalid amount. Top-up cancelled.\n");
        return 0;
    }

    simulateTimeout(3);
    printf("Top-up of Rp%d via %s successful!\n", amount, getPaymentMethodName(method));
    return amount;
}

int calculatePromoPrice(AppState *state);
void pushHistory(HistoryStack *s, Transaksi t) {
    if (s->top < 19) {
        s->data[++s->top] = t;
    } else {
        printf("History is full!\n");
    }
}


void prosesPembelianTiket(struct UserNode *currentUser, struct UserNode *head, 
                          AppState *state, HistoryStack *history, const char *bioskop, 
                          const char *film)
{
    char konfirmasi;
    char selectedFilm[50];
    char selectedBioskop[50];
    strcpy(selectedFilm, film);
    strcpy(selectedBioskop, bioskop);    
    char chosenTime[20];
    char chosenDate[15];
    char seat[10];

    getTodayDate(chosenDate); 
    
    printf("Do you want to buy a ticket? (y/n): ");
    scanf(" %c", &konfirmasi);

    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        printf("Cancelled.\n");
        return;
    }

    selectShowtime(chosenTime);
    selectSeat(seat);

    int finalPrice = TICKET_PRICE;

    if (currentUser->balance < finalPrice) {
        printf("\nInsufficient balance. Please top-up first!\n");
        int method = selectPaymentMethod();
        if (method != -1) {
            int amount = topUpPoints(state, method);
            currentUser->balance += amount;
            printf("Current balance: Rp.%d\n", currentUser->balance);
        }
    }

    char usePromo;
    printf("\nDo you want to use promo discount? (y/n): ");
    scanf(" %c", &usePromo);

    if (usePromo == 'y' || usePromo == 'Y') {
        if (state->promoFront != state->promoRear) {
            finalPrice = calculatePromoPrice(state);
        } else {
            printf("Sorry, you don't have a promo. Normal price will be applied.\n");
            finalPrice = TICKET_PRICE;
        }
    }    

    printf("Final ticket price: Rp.%d\n", finalPrice);

    if (currentUser->balance >= finalPrice) {
        currentUser->balance -= finalPrice;
        printf("\nPayment successful!\n");
        printf("Remaining balance: Rp.%d\n", currentUser->balance);

        int rewardPoints = (usePromo == 'y' || usePromo == 'Y') ? 5 : 6;
        currentUser->points += rewardPoints;
        printf("You earned %d M-Tix points!\n", rewardPoints);

        saveUsers(head);

        printf("\nTicket successfully purchased!\n");

        // Simpan ke historyStack
        Transaksi transaksiBaru;
        strcpy(transaksiBaru.username, currentUser->username);
        strcpy(transaksiBaru.bioskop, selectedBioskop);
        strcpy(transaksiBaru.film, selectedFilm);
        strcpy(transaksiBaru.jam, chosenTime);
        strcpy(transaksiBaru.tanggal, chosenDate);
        strcpy(transaksiBaru.kursi, seat);
        transaksiBaru.totalHarga = finalPrice;

        pushHistory(history, transaksiBaru);
    } else {
        printf("Balance still insufficient. Ticket purchase cancelled.\n");
    }
}

// function untuk main menu; main menu 5: Riwayat Transaksi Pemesanan Pengguna
void tampilkanHistory(HistoryStack *s, const char *username) 
{
    if (isEmpty(s)) {
        printf("There's no history.\n");
        return;
    }

    printf("\n===Transaction History %s===\n", username);
    for (int i = s->top; i >= 0; i--) {
        if (strcmp(s->data[i].username, username) == 0) {
            printf("Theater       : %s\n", s->data[i].bioskop);
            printf("Film          : %s\n", s->data[i].film);
            printf("Show Time     : %s\n", s->data[i].jam);
            printf("Date          : %s\n", s->data[i].tanggal);
            printf("Seat          : %s\n", s->data[i].kursi);
            printf("Total Price   : Rp %d\n", s->data[i].totalHarga);
            printf("---------------------------------\n");
        }
    }
}

void simpanSeluruhHistoryKeFile(HistoryStack *s, const char *username) 
{
    FILE *fp = fopen("history.txt", "a"); 
    if (fp == NULL) {
        printf("Error: Could not open history.txt\n");
        return;
    }

    for (int i = 0; i <= s->top; i++) {
        if (strcmp(s->data[i].username, username) == 0) {
            fprintf(fp, "%s;%s;%s;%s;%s;%s;%d\n",
                    s->data[i].username,
                    s->data[i].bioskop,
                    s->data[i].film,
                    s->data[i].jam,
                    s->data[i].tanggal,
                    s->data[i].kursi,
                    s->data[i].totalHarga);
        }
    }

    fclose(fp);
}

// function untuk main menu; main menu 6: Points
void updateUserPoints(struct UserNode *currentUser, int pointsToAdd, struct UserNode *head) 
{
    currentUser->points += pointsToAdd;

    saveUsers(head);

    printf("Points updated successfully! Your current points: %d\n", currentUser->points);
}

int deductPointsForTicket(struct UserNode *currentUser, int ticketPrice) 
{
    if (currentUser->points < ticketPrice) {
        return 0; 
    }

    currentUser->points -= ticketPrice;
    return 1; 
}

// function untuk main menu; main menu 7: Promo
AppState createAppState(int maxPromoQuota) {
    AppState state;
    state.balance = 0;
    state.promoQueue = malloc(maxPromoQuota * sizeof(int));
    state.promoFront = 0;
    state.promoRear = 0;
    state.promoIDCounter = 1;
    state.maxPromoQuota = maxPromoQuota;
    return state;
}

void destroyAppState(AppState *state) {
    if (state->promoQueue != NULL) {
        free(state->promoQueue);
        state->promoQueue = NULL;
    }
}

int claimRushPromo(AppState *state) 
{
    if ((state->promoRear + 1) % state->maxPromoQuota == state->promoFront) {
        printf("Promo queue is full.\n");
        return 0;
    }
    

    state->promoQueue[state->promoRear] = state->promoIDCounter++;
    state->promoRear = (state->promoRear + 1) % state->maxPromoQuota;
    return 1;
}

int calculatePromoPrice(AppState *state) 
{
    if (state->promoFront != state->promoRear) {
        state->promoFront = (state->promoFront + 1) % state->maxPromoQuota;
        return TICKET_PRICE * 0.8;
    }
    return TICKET_PRICE;
}

int calculateCashback(int totalCost) 
{
    return totalCost * 0.05;
}

int checkPromoQuota(AppState *state) 
{
    if (state->promoRear >= state->promoFront) {
        return state->maxPromoQuota - (state->promoRear - state->promoFront);
    } else {
        return state->promoFront - state->promoRear - 1;
    }
}

// function main menu
void userMenu(struct UserNode *currentUser, struct UserNode *head);

// function untuk int main; menu 2: login
void login(struct UserNode *head);

// freeList sebelum exit int main
void freeList(struct UserNode *head);

int main()
{
    struct UserNode *head = loadUser();
    int choice;

    do
    {
        printf("\nWelcome to M-tix!\n");
        printf("1. Sign up\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            signup(&head);
            saveUsers(head);
            break;
        case 2:
            login(head);
            break;
        case 3:
            printf("Thankyou for using our M-Tix Program! Goodbye!\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);
    freeList(head);
    return 0;
}

void signup(struct UserNode **head)
{
    struct UserNode *newUserNode = (struct UserNode *)malloc(sizeof(struct UserNode));
    if (newUserNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    printf("\nLet's register!\n");
    printf("Enter your username         : ");
    scanf("%19s", newUserNode->username);
    printf("Enter your email            : ");
    scanf("%49s", newUserNode->email);
    printf("Enter your 6-digit password : ");
    scanf("%6s", newUserNode->password);

    newUserNode->points = 0;
    newUserNode->balance = 0;
    newUserNode->next = *head;
    *head = newUserNode;

    printf("Signup successful!\n");
}

void saveUsers(struct UserNode *head)
{
    FILE *fp = fopen("akun.txt", "w");
    if (fp == NULL)
    {
        printf("Error: Unable to open file for writing.\n");
        return;
    }

    struct UserNode *current = head;
    while (current != NULL)
    {
        fprintf(fp, "%s#%s#%s#%d#%d\n", current->email, current->username,
                                        current->password, current->points, 
                                        current->balance);
    
        current = current->next;
    }
    fclose(fp);
}

void freeTheaterList(struct Bioskop *head)
{
    struct Bioskop *current = head;
    while (current != NULL)
    {
        struct Bioskop *temp = current;
        current = current->next;
        free(temp);
    }
}

void displayTheaters(Bioskop *head)
{
    Bioskop *current = head;
    int index = 1;
    printf("\nList of Movie Theaters:\n");
    while (current != NULL)
    {
        printf("%d. %s - %s\n", index++, current->bioskopName, current->bioskopMall);
        current = current->next;
    }
}

void seeAccount(struct UserNode *currentUser)
{
    printf("\n=== Your Account Information ===\n");
    printf("Email   : %s\n", currentUser->email);
    printf("Username: %s\n", currentUser->username);
    printf("Password: %s\n", currentUser->password);
    printf("Points  : %d\n", currentUser->points);
    printf("Balance : %d\n", currentUser->balance);
}

void deleteAccount(struct UserNode **head, struct UserNode *currentUser)
{
    struct UserNode *temp = *head, *prev = NULL;
    if (temp != NULL && temp == currentUser)
    {
        *head = temp->next;
        free(temp);
        printf("Account deleted successfully.\n");
        saveUsers(*head);
        return;
    }
    while (temp != NULL && temp != currentUser)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("Account not found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    saveUsers(*head);
}

void editAccount(struct UserNode *currentUser, struct UserNode *head)
{
    int choice;
    printf("\nYour Account\n");
    printf("1. Change Email\n");
    printf("2. Change Username\n");
    printf("3. Change Password\n");
    printf("4. Account Information\n");
    printf("5. Delete Account (Automatically Log Out)\n");
    printf("6. Back to Menu\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        printf("Enter new email: ");
        scanf("%s", currentUser->email);
        saveUsers(head);
        printf("Account updated successfully!\n");
        break;
    case 2:
        printf("Enter your username: ");
        scanf("%19s", currentUser->username);
        saveUsers(head);
        printf("Account updated successfully!\n");
        break;
    case 3:
        printf("Enter new 6-digit password: ");
        scanf("%6s", currentUser->password);
        saveUsers(head);
        printf("Account updated successfully!\n");
        break;
    case 4:
        seeAccount(currentUser);
        break;
    case 5:
        deleteAccount(&head, currentUser);
        printf("Exiting program...\n");
        freeList(head);
        exit(0);
    case 6:
        return;
    default:
        printf("Invalid choice.\n");
    }
}

Bioskop *selectTheater(Bioskop *head) {
    displayTheaters(head);
    Bioskop *current = head;
    char command;
    if (!current) {
        printf("No theaters available.\n");
        return NULL;
    }

    while (1) {
        printf("\n=== Theater Details ===\n");
        printf("Name        : %s\n", current->bioskopName);
        printf("Location    : %s\n", current->bioskopMall);
        printf("Address     : %s\n", current->bioskopAddress);
        printf("Phone       : %s\n", current->numberPhone);
        printf("\nPrev[P] / Next[N] / Select[S]\n");
        scanf(" %c", &command);

        if (command == 'P' || command == 'p'){
            if (current->prev) {
                current = current->prev;
            }
        } else if (command == 'N' || command == 'n') {
            if (current->next) {
                current = current->next;
            }
        } else if (command == 'S' || command == 's') {
            return current;
        } else {
            printf("Invalid input!\n");
        }
    } 
}

struct Film *buatNode(int filmID, char *filmTitle, char *genre, int tahun, float rating, char *batasUmur, int durasi)
{
    struct Film *baru = (struct Film *)malloc(sizeof(struct Film));
    baru->filmID = filmID;
    strcpy(baru->filmTitle, filmTitle);
    strcpy(baru->genre, genre);
    baru->tahun = tahun;
    baru->rating = rating;
    strcpy(baru->batasUmur, batasUmur);
    baru->durasi = durasi;
    baru->next = NULL;
    baru->prev = NULL;
    return baru;
}

void tampilkanSemuaFilm(struct Film *head)
{
    struct Film *current = head;
    int i = 1;
    printf("\nList of the Movies\n");
    while (current != NULL)
    {
        printf("%2d. %s\n", i, current->filmTitle);
        current = current->next;
        i++;
    }
}

struct Film *selectFilm(struct Film *head)
{
    tampilkanSemuaFilm(head);
    int pilih;

    printf("Enter number: ");
    scanf("%d", &pilih);

    struct Film *current = head;
    for (int i = 1; i < pilih && current != NULL; i++)
    {
        current = current->next;
    }
    if (!current)
    {
        printf("No Film available.\n");
        return NULL;
    }

    char command;
    do
    {
        printf("\n=== Film Details ===\n");
        printf("Film Title : %s\n", current->filmTitle);
        printf("Genre      : %s\n", current->genre);
        printf("Year       : %d\n", current->tahun);
        printf("Rate       : %.1f\n", current->rating);
        printf("Age Limit  : %s\n", current->batasUmur);
        printf("Duration   : %d minute\n", current->durasi);
        printf("\nPrev[P] / Next[N] / Select[S]\n");
        scanf(" %c", &command);

        if (command == 'P' || command == 'p')
        {
            if (current->prev)
            {
                current = current->prev;
            }
        }
        else if (command == 'N' || command == 'n')
        {
            if (current->next)
            {
                current = current->next;
            }
        }
        else if (command == 'S' || command == 's')
        {
            return current;
        }
    } while (current != NULL);
}

void freeFilmList(struct Film *head)
{
    struct Film *current = head;
    while (current != NULL)
    {
        struct Film *hapus = current;
        current = current->next;
        free(hapus);
    }
}

void userMenu(struct UserNode *currentUser, struct UserNode *head)
{
    int choice;
    AppState state = createAppState(10); 
    HistoryStack history = {.top = -1};
    char selectedBioskop[50] = "-";
    char selectedFilm[100] = "-";

    do
    {
        printf("\nWelcome to M-tix!\n");
        printf("1. About your account\n");
        printf("2. Movie Theaters\n");
        printf("3. Movies\n");
        printf("4. Buy a Ticket\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            editAccount(currentUser, head);
            break;
        case 2:
            Bioskop *bioskopList = loadTheaters();
            Bioskop *chosen = selectTheater(bioskopList);
            if (chosen != NULL) {
                strcpy(selectedBioskop, chosen->bioskopName);
            }
            freeTheaterList(bioskopList);
            break;
        case 3:
            struct Film *filmList = loadFilm();
            struct Film *chosenFilm = selectFilm(filmList);
            if (chosenFilm != NULL) {
                strcpy(selectedFilm, chosenFilm->filmTitle);
            }
            freeFilmList(filmList);
            break;
        case 4: 
            if (strcmp(selectedBioskop, "-") == 0 || strcmp(selectedFilm, "-") == 0) {
                printf("Please select a theater and a movie first before purchasing a ticket.\n");
                break;
            }        
            prosesPembelianTiket(currentUser, head, &state, &history, selectedBioskop, selectedFilm);
            break;
        case 5:
            printf("Exiting...\n");
            return;
        default:
            printf("Invalid choice. Please try again\n");
        }
    } while (choice != 5);
    destroyAppState(&state);
}

void login(struct UserNode *head)
{
    char username[20], password[7];
    printf("Enter your username: ");
    scanf("%19s", username);
    printf("Enter your password: ");
    scanf("%6s", password);

    struct UserNode *current = head;
    while (current != NULL)
    {
        if (strcmp(username, current->username) == 0)
        {
            if (strcmp(password, current->password) == 0)
            {
                printf("Login successful!\n");
                userMenu(current, head);
                return;
            }
            else
            {
                printf("Incorrect password.\n");
                return;
            }
        }
        current = current->next;
    }
    printf("Username not found. Please sign up first.\n");
}

void freeList(struct UserNode *head)
{
    struct UserNode *current = head;
    while (current != NULL)
    {
        struct UserNode *temp = current;
        current = current->next;
        free(temp);
    }
}