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
    int balance;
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

//BST, searching (lys)
Bioskop* searchBioskop(Bioskop* root, const char* targetName) {
    if (root == NULL) return NULL;

    int cmp = strcmp(targetName, root->bioskopName);
    if (cmp == 0) return root;
    else if (cmp < 0) return searchBioskop(root->prev, targetName); // kiri
    else return searchBioskop(root->next, targetName); // kanan
}

void freeTheaterList(struct Bioskop *head);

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

        sscanf(line, "%d%[^#]#%[^#]#%d#%f#%[^#]#%d", &filmID, filmTitle, genre, &tahun, &rating, batasUmur, &durasi);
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

//searching film by ID using interpolation
int getFilmCount(struct Film* head) {
    int count = 0;
    while (head) {
        count++;
        head = head->next;
    }
    return count;
}

void linkedListToArray(struct Film* head, struct Film** array) {
    int i = 0;
    while (head) {
        array[i++] = head;
        head = head->next;
    }
}

//quicksort untuk sorting dalam NOMOR 4, SEARCHING
void swap(struct Film **a, struct Film **b) {
    struct Film *temp = *a;
    *a = *b;
    *b = temp;
}

int partition(struct Film *arr[], int low, int high) {
    int pivot = arr[high]->filmID;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j]->filmID < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(struct Film *arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}


int getBioskopCount(Bioskop *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

void bioskopToArray(Bioskop *head, Bioskop **arr) {
    int i = 0;
    while (head != NULL) {
        arr[i++] = head;
        head = head->next;
    }
}

// mergesort untuk sort Descending
void mergeBioskop(Bioskop **arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Bioskop *L[n1], *R[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (strcmp(L[i]->bioskopName, R[j]->bioskopName) > 0) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortBioskop(Bioskop **arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortBioskop(arr, l, m);
        mergeSortBioskop(arr, m + 1, r);
        mergeBioskop(arr, l, m, r);
    }
}

//mergesort untuk sort Ascending
void mergeFilm(struct Film **arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    struct Film *L[n1], *R[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (strcmp(L[i]->filmTitle, R[j]->filmTitle) < 0)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortFilm(struct Film **arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSortFilm(arr, l, m);
        mergeSortFilm(arr, m + 1, r);
        mergeFilm(arr, l, m, r);
    }
}

struct Film* interpolationSearch(struct Film** arr, int n, int key) {
    int low = 0, high = n - 1;

    while (low <= high && key >= arr[low]->filmID && key <= arr[high]->filmID) {
        if (low == high) {
            if (arr[low]->filmID == key)
                return arr[low];
            return NULL;
        }

        int pos = low + (((double)(high - low) / (arr[high]->filmID - arr[low]->filmID)) * (key - arr[low]->filmID));

        if (arr[pos]->filmID == key)
            return arr[pos];
        if (arr[pos]->filmID < key)
            low = pos + 1;
        else
            high = pos - 1;
    }

    return NULL;
}

struct Film **filmHeap = NULL;
int filmHeapSize = 0;
int filmHeapCapacity = 0;

void initFilmHeap(int capacity) {
    filmHeap = malloc(sizeof(struct Film*) * capacity);
    filmHeapSize = 0;
    filmHeapCapacity = capacity;
}

void swapFilmHeap(int i, int j) {
    struct Film *temp = filmHeap[i];
    filmHeap[i] = filmHeap[j];
    filmHeap[j] = temp;
}

void heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (filmHeap[index]->rating > filmHeap[parent]->rating) {
            swapFilmHeap(index, parent);
            index = parent;
        } else break;
    }
}

void insertFilmToHeap(struct Film *film) {
    if (filmHeapSize == filmHeapCapacity) {
        filmHeapCapacity *= 2;
        filmHeap = realloc(filmHeap, sizeof(struct Film*) * filmHeapCapacity);
    }
    filmHeap[filmHeapSize] = film;
    heapifyUp(filmHeapSize);
    filmHeapSize++;
}

void heapifyDown(int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < filmHeapSize && filmHeap[left]->rating > filmHeap[largest]->rating)
        largest = left;
    if (right < filmHeapSize && filmHeap[right]->rating > filmHeap[largest]->rating)
        largest = right;

    if (largest != index) {
        swapFilmHeap(index, largest);
        heapifyDown(largest);
    }
}

void deleteTopMovie() {
    if (filmHeapSize == 0) {
        printf("Heap is empty.\n");
        return;
    }
    printf("Deleted top movie: %s (%.1f)\n", filmHeap[0]->filmTitle, filmHeap[0]->rating);
    filmHeap[0] = filmHeap[filmHeapSize - 1];
    filmHeapSize--;
    heapifyDown(0);
}

void printFilmHeap() {
    if (filmHeapSize == 0) {
        printf("No films in heap.\n");
        return;
    }
    for (int i = 0; i < filmHeapSize; i++) {
        printf("[%d] %s - Rating: %.1f\n", i + 1, filmHeap[i]->filmTitle, filmHeap[i]->rating);
    }
}


void freeFilmList(struct Film *head);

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

void prosesPembelianTiket(struct UserNode *currentUser, struct UserNode *head, 
                          AppState *state, const char *bioskop, 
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

    if (currentUser->balance >= finalPrice) {
        currentUser->balance -= finalPrice;
        printf("\nPayment successful!\n");
        printf("Remaining balance: Rp.%d\n", currentUser->balance);

        printf("You earned %d M-Tix points!\n", rewardPoints);

        saveUsers(head);

        printf("\nTicket successfully purchased!\n");
    } else {
        printf("Balance still insufficient. Ticket purchase cancelled.\n");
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
    int choice, pilihMovie, pilihList, pilihTheater, pilihList2;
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
             printf("\nMovie Theaters!\n");
             printf("1. Movie List\n"); //BST, farel
             printf("2. Insert New Movie Theater\n"); //BST, farel
             printf("3. Delete Movie Theater\n"); //BST, simul hapus leaf node, node dgn 1 child dan 2 child, farel
             printf("4. Sort (Descending)\n"); //sorting, pilih sendiri mau sort apa, olin
             printf("5. Search Movie Theater by Name\n"); //BST, lys
             printf("6. Back\n");
             scanf("%d", &pilihTheater);
             
             if (pilihTheater == 1) {
                printf("\nMovie List!\n");
                printf("1. Pre-Order\n");
                printf("2. In-Order\n");
                printf("3. Post-Order\n");
                printf("4. Back\n");
                scanf("%d", &pilihList);

                if (pilihList == 1) //function pre order
                else if (pilihList == 2) //function in order
                else if (pilihList == 3) //function post order
                else //balik ke movie theaters
             }
             else if (pilihTheater == 2) {
                //function insert new movie 
             }
             else if (pilihTheater == 3) {
                //function delete movie 
             }
            else if (pilihTheater == 4) {
                int count = getBioskopCount(bioskopList);
                if (count == 0) {
                    printf("No theaters available.\n");
                } else {
                    Bioskop *arr[count];
                    bioskopToArray(bioskopList, arr);
                    mergeSortBioskop(arr, 0, count - 1);

                    printf("\nSorted Theater List (Descending by Name):\n");
                    for (int i = 0; i < count; i++) {
                        printf("%d. %s - %s - %s - %s\n", i + 1,
                            arr[i]->bioskopName, arr[i]->bioskopMall,
                            arr[i]->bioskopAddress, arr[i]->numberPhone);
                    }
                }
            }
             else if (pilihTheater == 5) {
                char namaBioskop[50];
                printf("Enter the name of the cinema to search: ");
                scanf(" %[^\n]", namaBioskop);

                Bioskop* found = searchBioskop(bioskopRoot, namaBioskop);
                if (found) {
                    printf("Found!\n");
                    printf("Name: %s\nAddress: %s\nMall: %s\nPhone: %s\n", 
                        found->bioskopName, found->bioskopAddress, 
                        found->bioskopMall, found->numberPhone);
                } else {
                    printf("Not found.\n");
                }
             }
             else {
                printf("Back.\n");
             }
            freeTheaterList(bioskopList);
            break;
        case 3:
            struct Film *filmList = loadFilm();
             printf("\nMovies!\n");
             printf("1. Top Movie Rating\n"); //Binary heap, jes
             printf("2. Sort (Ascending)\n"); //sorting, pilih sendiri mau sort apa, olin
             printf("3. Search Movie by ID using Interpolation\n"); //searching, lys
             printf("4. Back\n");
             scanf("%d", &pilihMovie);

            if (pilihMovie == 1) {
                if (filmHeap == NULL) {
                    initFilmHeap(10);
                    struct Film *temp = filmList;
                    while (temp) {
                        insertFilmToHeap(temp);
                        temp = temp->next;
                    }
                }

                printf("\nTop Movie Rating!\n");
                printf("1. Top Movie List (Max Heap)\n");
                printf("2. Insert New Movie\n");
                printf("3. Delete Top Movie Data\n");
                printf("4. Back\n");
                scanf("%d", &pilihList2);

                if (pilihList2 == 1) {  //function yang nampilin list movie by rating (max heap)
                    printFilmHeap();
                } else if (pilihList2 == 2) {  //function insert new movie using binary heap
                    char title[100], genre[100], ageLimit[10];
                    int year, durasi;
                    float rating;
                    getchar();
                    printf("Enter film title: "); fgets(title, 100, stdin); title[strcspn(title, "\n")] = 0;
                    printf("Enter genre: "); fgets(genre, 100, stdin); genre[strcspn(genre, "\n")] = 0;
                    printf("Enter year: "); scanf("%d", &year);
                    printf("Enter rating: "); scanf("%f", &rating);
                    printf("Enter age limit: "); scanf("%s", ageLimit);
                    printf("Enter duration (minutes): "); scanf("%d", &durasi);

                    struct Film *newFilm = buatNode(999, title, genre, year, rating, ageLimit, durasi);
                    insertFilmToHeap(newFilm);
                    printf("Film inserted to heap successfully.\n");
                } else if (pilihList2 == 3) {  //function delete data teratas pakai heap
                    deleteTopMovie();
                } else {
                    printf("Returning to movie menu...\n");
                }
            }


            else if (pilihMovie == 2) {
                int filmCount = getFilmCount(filmList);
                if (filmCount == 0) {
                    printf("No films available.\n");
                } else {
                    struct Film* filmArray[filmCount];
                    linkedListToArray(filmList, filmArray);

                    mergeSortFilm(filmArray, 0, filmCount - 1); // Ascending berdasarkan judul

                    printf("\nSorted Movie List (Ascending by Title):\n");
                    for (int i = 0; i < filmCount; i++) {
                        printf("ID: %d\nTitle: %s\nGenre: %s\nYear: %d\nRating: %.1f\nAge: %s\nDuration: %d minutes\n\n",
                            filmArray[i]->filmID, filmArray[i]->filmTitle, filmArray[i]->genre,
                            filmArray[i]->tahun, filmArray[i]->rating,
                            filmArray[i]->batasUmur, filmArray[i]->durasi);
                    }
                }
            }
             else if (pilihMovie == 3) {
                int filmCount = getFilmCount(filmList);
                struct Film* filmArray[filmCount];
                linkedListToArray(filmList, filmArray);

                quickSort(filmArray, 0, filmCount - 1); //untuk searching, BUKAN NOMOR 3

                int idTarget;
                printf("Enter the film ID to search: ");
                scanf("%d", &idTarget);

                struct Film* result = interpolationSearch(filmArray, filmCount, idTarget);
                if (result) {
                    printf("Found!\n");
                    printf("Film: %s (%d)\nGenre: %s\nRating: %.1f\n", 
                        result->filmTitle, result->tahun, result->genre, result->rating);
                } else {
                    printf("Film not found.\n");
                }
             }
             else {
                //balik ke main menu 
             }
            freeFilmList(filmList);
            break;
        case 4: 
            if (strcmp(selectedBioskop, "-") == 0 || strcmp(selectedFilm, "-") == 0) {
                printf("Please select a theater and a movie first before purchasing a ticket.\n");
                break;
            }        
            prosesPembelianTiket(currentUser, head, selectedBioskop, selectedFilm);
            break;
        case 5:
            printf("Exiting...\n");
            return;
        default:
            printf("Invalid choice. Please try again\n");
        }
    } while (choice != 5);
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
