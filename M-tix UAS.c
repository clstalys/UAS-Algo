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
    int bioskopID;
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
    int idCounter = 1;
    while (fgets(line, sizeof(line), fp))
    {
        struct Bioskop *newNode = (struct Bioskop *)malloc(sizeof(struct Bioskop));
        if (newNode == NULL)
        {
            printf("Memory allocation failed.\n");
            fclose(fp);
            return head;
        }
        int id;
        sscanf(line, "%d#%49[^#]#%49[^#]#%99[^#]#%19[^\n]", &id,
               newNode->bioskopName,
               newNode->bioskopMall,
               newNode->bioskopAddress,
               newNode->numberPhone);
        newNode->bioskopID = id;

        newNode->next = NULL;

        if (head == NULL)
        {
            newNode->prev = NULL;
            head = tail = newNode;
        }
        else
        {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }
    fclose(fp);
    return head;
}

// BST, searching (lys)
Bioskop *searchBioskop(Bioskop *root, const char *targetName)
{
    if (root == NULL)
        return NULL;

    int cmp = strcmp(targetName, root->bioskopName);
    if (cmp == 0)
        return root;
    else if (cmp < 0)
        return searchBioskop(root->prev, targetName);
    else
        return searchBioskop(root->next, targetName);
}

int getBioskopCount(Bioskop *head)
{
    int count = 0;
    while (head != NULL)
    {
        count++;
        head = head->next;
    }
    return count;
}

void bioskopToArray(Bioskop *head, Bioskop **arr)
{
    int i = 0;
    while (head != NULL)
    {
        arr[i++] = head;
        head = head->next;
    }
}

void freeTheaterList(struct Bioskop *head);

// function untuk main menu; main menu 3: Film yang sedang tayang & File Processing listFilm.txt
struct Film *buatNode(int filmID, char *filmTitle, char *genre, int tahun, float rating, char *batasUmur, int durasi);
struct Film *loadFilm()
{
    FILE *file = fopen("ListFilm.txt", "r");
    if (file == NULL)
    {
        printf("Error: Could not open ListFilm.txt\n");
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

        if (sscanf(line, "%99[^#]#%99[^#]#%d#%f#%9[^#]#%d", filmTitle, genre, &tahun, &rating, batasUmur, &durasi) == 6)
        {
            struct Film *nodeBaru = buatNode(filmID_counter++, filmTitle, genre, tahun, rating, batasUmur, durasi);

            if (head == NULL)
            {
                head = tail = nodeBaru;
            }
            else
            {
                tail->next = nodeBaru;
                nodeBaru->prev = tail;
                tail = nodeBaru;
            }
        }
    }
    fclose(file);
    return head;
}

// searching film by ID using binary search
int getFilmCount(struct Film *head)
{
    int count = 0;
    while (head)
    {
        count++;
        head = head->next;
    }
    return count;
}

void linkedListToArray(struct Film *head, struct Film **array)
{
    int i = 0;
    while (head)
    {
        array[i++] = head;
        head = head->next;
    }
}

// quicksort untuk sorting dalam NOMOR 4, SEARCHING
void swap(struct Film **a, struct Film **b)
{
    struct Film *temp = *a;
    *a = *b;
    *b = temp;
}

int partition(struct Film *arr[], int low, int high)
{
    int pivot = arr[high]->filmID;
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j]->filmID < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(struct Film *arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

struct Film *binarySearchFilm(struct Film **arr, int n, int key)
{
    int low = 0, high = n - 1;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (arr[mid]->filmID == key)
            return arr[mid];
        else if (arr[mid]->filmID < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return NULL;
}

// insertion sort untuk sort Descending
void insertionSortBioskopByIDDesc(Bioskop **arr, int n)
{
    for (int i = 1; i < n; i++)
    {
        Bioskop *key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j]->bioskopID < key->bioskopID)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// mergesort untuk sort Ascending
void mergeFilm(struct Film **arr, int l, int m, int r)
{
    int n1 = m - l + 1;
    int n2 = r - m;

    struct Film *L[n1], *R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2)
    {
        if (strcmp(L[i]->filmTitle, R[j]->filmTitle) < 0)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSortFilm(struct Film **arr, int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;
        mergeSortFilm(arr, l, m);
        mergeSortFilm(arr, m + 1, r);
        mergeFilm(arr, l, m, r);
    }
}

struct Film **filmHeap = NULL;
int filmHeapSize = 0;
int filmHeapCapacity = 0;

void initFilmHeap(int capacity)
{
    filmHeap = malloc(sizeof(struct Film *) * capacity);
    filmHeapSize = 0;
    filmHeapCapacity = capacity;
}

void swapFilmHeap(int i, int j)
{
    struct Film *temp = filmHeap[i];
    filmHeap[i] = filmHeap[j];
    filmHeap[j] = temp;
}

void heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (filmHeap[index]->rating > filmHeap[parent]->rating)
        {
            swapFilmHeap(index, parent);
            index = parent;
        }
        else
            break;
    }
}

void insertFilmToHeap(struct Film *film)
{
    if (filmHeapSize == filmHeapCapacity)
    {
        filmHeapCapacity *= 2;
        filmHeap = realloc(filmHeap, sizeof(struct Film *) * filmHeapCapacity);
    }
    filmHeap[filmHeapSize] = film;
    heapifyUp(filmHeapSize);
    filmHeapSize++;
}

void heapifyDown(int index)
{
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < filmHeapSize && filmHeap[left]->rating > filmHeap[largest]->rating)
        largest = left;
    if (right < filmHeapSize && filmHeap[right]->rating > filmHeap[largest]->rating)
        largest = right;

    if (largest != index)
    {
        swapFilmHeap(index, largest);
        heapifyDown(largest);
    }
}

void deleteTopMovie()
{
    if (filmHeapSize == 0)
    {
        printf("Heap is empty.\n");
        return;
    }
    filmHeap[0] = filmHeap[filmHeapSize - 1];
    filmHeapSize--;
    heapifyDown(0);
}

void printFilmHeapSorted()
{
    if (filmHeapSize == 0)
    {
        printf("No films in heap.\n");
        return;
    }

    int backupSize = filmHeapSize;
    struct Film **backup = malloc(sizeof(struct Film *) * backupSize);
    for (int i = 0; i < backupSize; i++)
    {
        backup[i] = filmHeap[i];
    }

    printf("\nTop Movie List (MAX Heap):\n");
    while (filmHeapSize > 0)
    {
        struct Film *f = filmHeap[0];
        if (f != NULL && strlen(f->filmTitle) > 0)
        {
            printf("Title    : %s\n", f->filmTitle);
            printf("Genre    : %s\n", f->genre);
            printf("Year     : %d\n", f->tahun);
            printf("Rating   : %.1f\n", f->rating);
            printf("Age Limit: %s\n", f->batasUmur);
            printf("Duration : %d minutes\n\n", f->durasi);
        }
        deleteTopMovie();
    }

    filmHeapSize = 0;
    for (int i = 0; i < backupSize; i++)
    {
        insertFilmToHeap(backup[i]);
    }
    free(backup);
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

    if (choice >= 1 && choice <= 5)
    {
        strcpy(chosenTime, showtimes[choice - 1]);
        printf("You selected showtime %s\n", chosenTime);
    }
    else
    {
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
    if (method < 1 || method > 5)
    {
        printf("Invalid choice. Top-up cancelled.\n");
        return -1;
    }
    return method;
}

const char *getPaymentMethodName(int method)
{
    switch (method)
    {
    case 1:
        return "Dana";
    case 2:
        return "GoPay";
    case 3:
        return "SAKUKU";
    case 4:
        return "Allo Bank";
    case 5:
        return "Mandiri Virtual Account";
    default:
        return "Unknown";
    }
}

void simulateTimeout(int seconds)
{
    printf("\nProcessing payment");
    for (int i = 0; i < seconds; i++)
    {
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

    if (amount <= 0)
    {
        printf("Invalid amount. Top-up cancelled.\n");
        return 0;
    }

    simulateTimeout(3);
    printf("Top-up of Rp%d via %s successful!\n", amount, getPaymentMethodName(method));
    return amount;
}

int calculatePromoPrice(AppState *state);

int rewardPoints = 50;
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

    if (konfirmasi != 'y' && konfirmasi != 'Y')
    {
        printf("Cancelled.\n");
        return;
    }

    selectShowtime(chosenTime);
    selectSeat(seat);

    int finalPrice = TICKET_PRICE;

    if (currentUser->balance < finalPrice)
    {
        printf("\nInsufficient balance. Please top-up first!\n");
        int method = selectPaymentMethod();
        if (method != -1)
        {
            int amount = topUpPoints(state, method);
            currentUser->balance += amount;
            printf("Current balance: Rp.%d\n", currentUser->balance);
        }
    }

    if (currentUser->balance >= finalPrice)
    {
        currentUser->balance -= finalPrice;
        printf("\nPayment successful!\n");
        printf("Remaining balance: Rp.%d\n", currentUser->balance);

        printf("You earned %d M-Tix points!\n", rewardPoints);

        saveUsers(head);

        printf("\nTicket successfully purchased!\n");
    }
    else
    {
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
        {
            Bioskop *bioskopList = loadTheaters();
            printf("\nMovie Theaters!\n");
            printf("1. Movie List\n");               // BST, farel
            printf("2. Insert New Movie Theater\n"); // BST, farel
            printf("3. Delete Movie Theater\n");     // BST, simul hapus leaf node, node dgn 1 child dan 2 child, farel (simul di laporan)
            printf("4. Sort (Descending)\n");
            printf("5. Search Movie Theater by Name\n");
            printf("6. Back\n");
            scanf("%d", &pilihTheater);

            if (pilihTheater == 1)
            {
                printf("\nMovie List!\n");
                printf("1. Pre-Order\n");
                printf("2. In-Order\n");
                printf("3. Post-Order\n");
                printf("4. Back\n");
                printf("5. Enter your choice: \n");
                scanf("%d", &pilihList);

                if (pilihList == 1)
                {
                    // function pre order
                }
                else if (pilihList == 2)
                {
                    // function in order
                }
                else if (pilihList == 3)
                {
                    // function post order
                }
                else
                    printf("Back.\n"); // balik ke movie theaters
            }
            else if (pilihTheater == 2)
            {
                // function insert new movie
            }
            else if (pilihTheater == 3)
            {
                // function delete movie
            }
            else if (pilihTheater == 4)
            {
                int count = getBioskopCount(bioskopList);
                if (count == 0)
                {
                    printf("No theaters available.\n");
                }
                else
                {
                    Bioskop *arr[count];
                    bioskopToArray(bioskopList, arr);
                    insertionSortBioskopByIDDesc(arr, count);

                    printf("\nSorted Theater List (Descending by ID):\n");
                    for (int i = 0; i < count; i++)
                    {
                        printf("ID: %d\nNama: %s\nMall: %s\nAlamat: %s\nTelp: %s\n\n",
                               arr[i]->bioskopID,
                               arr[i]->bioskopName,
                               arr[i]->bioskopMall,
                               arr[i]->bioskopAddress,
                               arr[i]->numberPhone);
                    }
                }
            }
            else if (pilihTheater == 5)
            {
                char namaBioskop[50];
                printf("Enter the name of the cinema to search: ");
                scanf(" %[^\n]", namaBioskop);

                Bioskop *found = searchBioskop(bioskopList, namaBioskop);
                if (found)
                {
                    printf("Found!\n");
                    printf("ID: %d\nName: %s\nAddress: %s\nMall: %s\nPhone: %s\n",
                           found->bioskopID, found->bioskopName, found->bioskopAddress,
                           found->bioskopMall, found->numberPhone);
                }
                else
                {
                    printf("Not found.\n");
                }
            }
            else
            {
                printf("Back.\n");
            }
            freeTheaterList(bioskopList);
            break;
        }
        case 3:
        {
            struct Film *filmList = loadFilm();
            printf("\nMovies!\n");
            printf("1. Top Movie Rating\n");
            printf("2. Sort (Ascending)\n");
            printf("3. Search Movie by ID using Binary Search\n");
            printf("4. Back\n");
            printf("5. Enter your choice: \n");
            scanf("%d", &pilihMovie);

            if (pilihMovie == 1)
            {
                if (filmHeap == NULL)
                {
                    initFilmHeap(10);
                    struct Film *temp = filmList;
                    while (temp)
                    {
                        insertFilmToHeap(temp);
                        temp = temp->next;
                    }
                }

                do
                {
                    printf("\nTop Movie Rating!\n");
                    printf("1. Top Movie List (Max Heap)\n");
                    printf("2. Insert New Movie\n");
                    printf("3. Delete Top Movie Data\n");
                    printf("4. Back\n");
                    printf("Enter your choice: ");
                    scanf("%d", &pilihList2);

                    if (pilihList2 == 1)
                    {
                        printFilmHeapSorted();
                    }
                    else if (pilihList2 == 2)
                    {
                        char title[100], genre[100], ageLimit[10];
                        int year, durasi;
                        float rating;
                        getchar();
                        printf("Enter film title        : ");
                        fgets(title, 100, stdin);
                        title[strcspn(title, "\n")] = 0;
                        printf("Enter genre             : ");
                        fgets(genre, 100, stdin);
                        genre[strcspn(genre, "\n")] = 0;
                        printf("Enter year              : ");
                        scanf("%d", &year);
                        printf("Enter rating            : ");
                        scanf("%f", &rating);
                        printf("Enter age limit         : ");
                        scanf("%s", ageLimit);
                        printf("Enter duration (minutes): ");
                        scanf("%d", &durasi);

                        struct Film *newFilm = buatNode(999, title, genre, year, rating, ageLimit, durasi);
                        insertFilmToHeap(newFilm);
                        printf("Film inserted to heap successfully.\n");
                    }
                    else if (pilihList2 == 3)
                    {
                        deleteTopMovie();
                        printf("Top movie deleted from heap.\n");
                    }
                    else if (pilihList2 != 4)
                    {
                        printf("Invalid choice. Please try again.\n");
                    }

                } while (pilihList2 != 4);
            }
            else if (pilihMovie == 2)
            {
                int filmCount = getFilmCount(filmList);
                if (filmCount == 0)
                {
                    printf("No films available.\n");
                }
                else
                {
                    struct Film *filmArray[filmCount];
                    linkedListToArray(filmList, filmArray);

                    mergeSortFilm(filmArray, 0, filmCount - 1);

                    printf("\nSorted Movie List (Ascending by Title):\n");
                    for (int i = 0; i < filmCount; i++)
                    {
                        printf("ID: %d\nTitle: %s\nGenre: %s\nYear: %d\nRating: %.1f\nAge: %s\nDuration: %d minutes\n\n",
                               filmArray[i]->filmID, filmArray[i]->filmTitle, filmArray[i]->genre,
                               filmArray[i]->tahun, filmArray[i]->rating,
                               filmArray[i]->batasUmur, filmArray[i]->durasi);
                    }
                }
            }
            else if (pilihMovie == 3)
            {
                int filmCount = getFilmCount(filmList);
                struct Film *filmArray[filmCount];
                linkedListToArray(filmList, filmArray);

                quickSort(filmArray, 0, filmCount - 1); // untuk searching, BUKAN NOMOR 3

                int idTarget;
                printf("Enter the film ID to search: ");
                scanf("%d", &idTarget);

                struct Film *result = binarySearchFilm(filmArray, filmCount, idTarget);
                if (result)
                {
                    printf("Found!\n");
                    printf("Film: %s (%d)\nGenre: %s\nRating: %.1f\n",
                           result->filmTitle, result->tahun, result->genre, result->rating);
                }
                else
                {
                    printf("Film not found.\n");
                }
            }
            else
            {
                // balik ke main menu
            }
            freeFilmList(filmList);
            break;
        }
        case 4:
            if (strcmp(selectedBioskop, "-") == 0 || strcmp(selectedFilm, "-") == 0)
            {
                printf("Please select a theater and a movie first before purchasing a ticket.\n");
                break;
            }
            AppState appState = {currentUser->balance};
            prosesPembelianTiket(currentUser, head, &appState, selectedBioskop, selectedFilm);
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

// ============================
// === Fitur BST untuk Bioskop ===
// ============================

typedef struct BioskopNode
{
    int id;
    char nama[50];
    struct BioskopNode *left, *right;
} BioskopNode;

BioskopNode *createBioskopNode(int id, const char *nama)
{
    BioskopNode *newNode = (BioskopNode *)malloc(sizeof(BioskopNode));
    newNode->id = id;
    strcpy(newNode->nama, nama);
    newNode->left = newNode->right = NULL;
    return newNode;
}

BioskopNode *insertBioskopBST(BioskopNode *root, int id, const char *nama)
{
    if (root == NULL)
        return createBioskopNode(id, nama);
    if (strcmp(nama, root->nama) < 0)
        root->left = insertBioskopBST(root->left, id, nama);
    else if (strcmp(nama, root->nama) > 0)
        root->right = insertBioskopBST(root->right, id, nama);
    return root;
}

BioskopNode *searchBioskopBST(BioskopNode *root, const char *nama)
{
    if (root == NULL || strcmp(root->nama, nama) == 0)
        return root;
    if (strcmp(nama, root->nama) < 0)
        return searchBioskopBST(root->left, nama);
    else
        return searchBioskopBST(root->right, nama);
}

void inOrderTraversal(BioskopNode *root)
{
    if (root)
    {
        inOrderTraversal(root->left);
        printf("ID: %d, Nama: %s\n", root->id, root->nama);
        inOrderTraversal(root->right);
    }
}

BioskopNode *findMin(BioskopNode *node)
{
    while (node->left)
        node = node->left;
    return node;
}

BioskopNode *deleteBioskopBST(BioskopNode *root, const char *nama)
{
    if (root == NULL)
        return NULL;
    if (strcmp(nama, root->nama) < 0)
        root->left = deleteBioskopBST(root->left, nama);
    else if (strcmp(nama, root->nama) > 0)
        root->right = deleteBioskopBST(root->right, nama);
    else
    {
        if (root->left == NULL)
        {
            BioskopNode *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)
        {
            BioskopNode *temp = root->left;
            free(root);
            return temp;
        }
        else
        {
            BioskopNode *temp = findMin(root->right);
            root->id = temp->id;
            strcpy(root->nama, temp->nama);
            root->right = deleteBioskopBST(root->right, temp->nama);
        }
    }
    return root;
}

void fiturBSTBioskop()
{
    BioskopNode *root = NULL;
    int id, pilih;
    char nama[50];
    do
    {
        printf("\n--- Fitur BST Bioskop ---\n");
        printf("1. Tambah bioskop\n");
        printf("2. Lihat semua bioskop (inorder)\n");
        printf("3. Cari bioskop\n");
        printf("4. Hapus bioskop\n");
        printf("5. Kembali\n");
        printf("Pilihan Anda: ");
        scanf("%d", &pilih);
        getchar();

        switch (pilih)
        {
        case 1:
            printf("Masukkan ID bioskop: ");
            scanf("%d", &id);
            getchar();
            printf("Masukkan nama bioskop: ");
            fgets(nama, sizeof(nama), stdin);
            nama[strcspn(nama, "\n")] = 0;
            root = insertBioskopBST(root, id, nama);
            printf("Bioskop ditambahkan.\n");
            break;
        case 2:
            printf("\nDaftar bioskop (inorder):\n");
            inOrderTraversal(root);
            break;
        case 3:
            printf("Masukkan nama bioskop yang dicari: ");
            fgets(nama, sizeof(nama), stdin);
            nama[strcspn(nama, "\n")] = 0;
            {
                BioskopNode *hasil = searchBioskopBST(root, nama);
                if (hasil)
                    printf("Ditemukan: ID %d - %s\n", hasil->id, hasil->nama);
                else
                    printf("Tidak ditemukan.\n");
            }
            break;
        case 4:
            printf("Masukkan nama bioskop yang ingin dihapus: ");
            fgets(nama, sizeof(nama), stdin);
            nama[strcspn(nama, "\n")] = 0;
            root = deleteBioskopBST(root, nama);
            printf("(Jika ada) Bioskop dihapus.\n");
            break;
        case 5:
            printf("Kembali ke menu utama.\n");
            break;
        default:
            printf("Pilihan tidak valid.\n");
        }
    } while (pilih != 5);
}
// === Akhir Fitur BST ===