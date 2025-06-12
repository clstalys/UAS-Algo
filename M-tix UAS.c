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
    struct Bioskop *next, *prev;  // for doubly linked list
    struct Bioskop *left, *right; // for BST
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

// User account functions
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

void deleteAccount(struct UserNode **head, struct UserNode *currentUser);
void editAccount(struct UserNode *currentUser, struct UserNode *head);
void seeAccount(struct UserNode *currentUser);

// Bioskop (Theater) functions

// Load theaters as doubly linked list from file bioskop.txt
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
        int id;
        sscanf(line, "%d#%49[^#]#%49[^#]#%99[^#]#%19[^\n]", &id,
               newNode->bioskopName,
               newNode->bioskopMall,
               newNode->bioskopAddress,
               newNode->numberPhone);
        newNode->bioskopID = id;

        newNode->next = NULL;
        newNode->prev = NULL;
        newNode->left = NULL;
        newNode->right = NULL;

        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
    fclose(fp);
    return head;
}

// Save BST theater structure to file inorder
void saveBioskopBSTToFile(FILE *fp, Bioskop *root) {
    if (root == NULL) return;

    saveBioskopBSTToFile(fp, root->left);
    fprintf(fp, "%d#%s#%s#%s#%s\n", root->bioskopID, root->bioskopName,
            root->bioskopMall, root->bioskopAddress, root->numberPhone);
    saveBioskopBSTToFile(fp, root->right);
}

void saveBioskopBST(Bioskop *root) {
    FILE *fp = fopen("bioskop.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not write to bioskop.txt\n");
        return;
    }
    saveBioskopBSTToFile(fp, root);
    fclose(fp);
}

// Create a new Bioskop node fully initialized
Bioskop *createBioskop(int bioskopID, const char *bioskopName, const char *bioskopMall,
                       const char *bioskopAddress, const char *numberPhone)
{
    Bioskop *newNode = (Bioskop *)malloc(sizeof(Bioskop));
    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    newNode->bioskopID = bioskopID;
    strncpy(newNode->bioskopName, bioskopName, sizeof(newNode->bioskopName));
    strncpy(newNode->bioskopMall, bioskopMall, sizeof(newNode->bioskopMall));
    strncpy(newNode->bioskopAddress, bioskopAddress, sizeof(newNode->bioskopAddress));
    strncpy(newNode->numberPhone, numberPhone, sizeof(newNode->numberPhone));
    newNode->next = newNode->prev = NULL;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert a Bioskop node into BST based on bioskopName (lex order)
Bioskop *insertBioskopBST(Bioskop *root, Bioskop *newNode)
{
    if (root == NULL)
        return newNode;

    if (strcmp(newNode->bioskopName, root->bioskopName) < 0)
        root->left = insertBioskopBST(root->left, newNode);
    else if (strcmp(newNode->bioskopName, root->bioskopName) > 0)
        root->right = insertBioskopBST(root->right, newNode);

    return root;
}

// Build BST from linked list of theaters
Bioskop *buildBSTFromList(Bioskop *list) {
    Bioskop *root = NULL;
    while (list != NULL) {
        Bioskop *newNode = createBioskop(
            list->bioskopID,
            list->bioskopName,
            list->bioskopMall,
            list->bioskopAddress,
            list->numberPhone
        );
        root = insertBioskopBST(root, newNode);
        list = list->next;
    }
    return root;
}

// Traversal functions
void inOrderTraversal(Bioskop *root)
{
    if (root)
    {
        inOrderTraversal(root->left);
        printf("ID: %d\nMovie Theaters: %s\nMall: %s\nAddress: %s\nPhone: %s\n\n",
               root->bioskopID, root->bioskopName, root->bioskopMall,
               root->bioskopAddress, root->numberPhone);
        inOrderTraversal(root->right);
    }
}

void preOrderTraversal(Bioskop *root)
{
    if (root)
    {
        printf("ID: %d\nMovie Theater: %s\nMall: %s\nAddress: %s\nPhone: %s\n\n",
               root->bioskopID, root->bioskopName, root->bioskopMall,
               root->bioskopAddress, root->numberPhone);
        preOrderTraversal(root->left);
        preOrderTraversal(root->right);
    }
}

void postOrderTraversal(Bioskop *root)
{
    if (root)
    {
        postOrderTraversal(root->left);
        postOrderTraversal(root->right);
        printf("ID: %d\nMovie Theater: %s\nMall: %s\nAddress: %s\nPhone: %s\n\n",
               root->bioskopID, root->bioskopName, root->bioskopMall,
               root->bioskopAddress, root->numberPhone);
    }
}

// Find minimum node in BST (leftmost)
Bioskop *findMin(Bioskop *node)
{
    while (node->left)
        node = node->left;
    return node;
}

// Delete a Bioskop node in BST by bioskopName
Bioskop *deleteBioskopBST(Bioskop *root, const char *bioskopName)
{
    if (root == NULL)
        return NULL;
    if (strcmp(bioskopName, root->bioskopName) < 0)
        root->left = deleteBioskopBST(root->left, bioskopName);
    else if (strcmp(bioskopName, root->bioskopName) > 0)
        root->right = deleteBioskopBST(root->right, bioskopName);
    else
    {
        if (root->left == NULL)
        {
            Bioskop *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)
        {
            Bioskop *temp = root->left;
            free(root);
            return temp;
        }
        else
        {
            Bioskop *temp = findMin(root->right);
            root->bioskopID = temp->bioskopID;
            strcpy(root->bioskopName, temp->bioskopName);
            strcpy(root->bioskopMall, temp->bioskopMall);
            strcpy(root->bioskopAddress, temp->bioskopAddress);
            strcpy(root->numberPhone, temp->numberPhone);
            root->right = deleteBioskopBST(root->right, temp->bioskopName);
        }
    }
    return root;
}

// Search BST by bioskopName
Bioskop *searchBioskopBST(Bioskop *root, const char *bioskopName)
{
    if (root == NULL || strcmp(root->bioskopName, bioskopName) == 0)
        return root;
    if (strcmp(bioskopName, root->bioskopName) < 0)
        return searchBioskopBST(root->left, bioskopName);
    else
        return searchBioskopBST(root->right, bioskopName);
}

// Double-linked list helpers for bioskop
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

void freeBioskopBST(Bioskop *root)
{
    if (root == NULL) return;
    freeBioskopBST(root->left);
    freeBioskopBST(root->right);
    free(root);
}

// Film functions

struct Film *buatNode(int filmID, char *filmTitle, char *genre, int tahun, float rating, char *batasUmur, int durasi)
{
    struct Film *baru = (struct Film *)malloc(sizeof(struct Film));
    if (!baru) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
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

struct Film *loadFilm()
{
    FILE *file = fopen("listFilm.txt", "r"); // lowercase 'listFilm.txt' from UAS version for consistency
    if (file == NULL)
    {
        printf("Error: Could not open listFilm.txt\n");
        return NULL;
    }

    char line[250];
    struct Film *head = NULL, *tail = NULL;

    while (fgets(line, sizeof(line), file))
    {
        char filmTitle[100], genre[100], batasUmur[10];
        int tahun, durasi, filmID;
        float rating;

        if (sscanf(line, "%d#%99[^#]#%99[^#]#%d#%f#%9[^#]#%d", &filmID, filmTitle, genre, &tahun, &rating, batasUmur, &durasi) == 7)
        {
            struct Film *nodeBaru = buatNode(filmID, filmTitle, genre, tahun, rating, batasUmur, durasi);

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

void appendFilmToFile(struct Film *film) {
    FILE *file = fopen("listFilm.txt", "a"); // lowercase file to match loadFilm
    if (!file) {
        printf("Failed to open listFilm.txt for appending.\n");
        return;
    }

    fprintf(file, "%d#%s#%s#%d#%.1f#%s#%d\n",
        film->filmID, film->filmTitle, film->genre, film->tahun,
        film->rating, film->batasUmur, film->durasi);

    fclose(file);
}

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

typedef struct {
    struct Film **heap;
    int size;
    int capacity;
} FilmHeap;

void initFilmHeap(FilmHeap *fh, int capacity) {
    fh->heap = malloc(sizeof(struct Film*) * capacity);
    fh->size = 0;
    fh->capacity = capacity;
}

void swapFilm(struct Film **a, struct Film **b) {
    struct Film *temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(FilmHeap *fh, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (fh->heap[index]->rating > fh->heap[parent]->rating) {
            swapFilm(&fh->heap[index], &fh->heap[parent]);
            index = parent;
        } else break;
    }
}

void insertFilmToHeap(FilmHeap *fh, struct Film *film) {
    if (fh->size == fh->capacity) {
        fh->capacity *= 2;
        fh->heap = realloc(fh->heap, sizeof(struct Film*) * fh->capacity);
    }

    struct Film *copy = (struct Film *)malloc(sizeof(struct Film));
    if (!copy) {
        printf("Memory allocation failed.\n");
        return;
    }
    memcpy(copy, film, sizeof(struct Film));
    copy->next = NULL;
    copy->prev = NULL;

    fh->heap[fh->size] = copy;
    heapifyUp(fh, fh->size);
    fh->size++;
}

void heapifyDown(FilmHeap *fh, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < fh->size && fh->heap[left]->rating > fh->heap[largest]->rating)
        largest = left;
    if (right < fh->size && fh->heap[right]->rating > fh->heap[largest]->rating)
        largest = right;

    if (largest != index) {
        swapFilm(&fh->heap[index], &fh->heap[largest]);
        heapifyDown(fh, largest);
    }
}

void deleteTopMovie(FilmHeap *fh) {
    if (fh->size == 0) {
        printf("Heap is empty.\n");
        return;
    }

    // Simpan data film paling atas (rating tertinggi)
    struct Film *top = fh->heap[0];
    int delID = top->filmID;

    // Hapus dari heap
    free(fh->heap[0]);
    fh->heap[0] = fh->heap[fh->size - 1];
    fh->size--;
    if (fh->size > 0) {
        heapifyDown(fh, 0);
    }

    // Hapus dari file listFilm.txt
    FILE *file = fopen("listFilm.txt", "r");
    FILE *temp = fopen("listFilmtemp.txt", "w");

    if (!file || !temp) {
        printf("Failed to open files.\n");
        if (file) fclose(file);
        if (temp) fclose(temp);
        return;
    }

    char line[256];
    int currentID;

    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%d#", &currentID) == 1 && currentID == delID) {
            continue;
        }
        fputs(line, temp);
    }

    fclose(file);
    fclose(temp);

    // Overwrite listFilm.txt
    remove("listFilm.txt");
    rename("listFilmtemp.txt", "listFilm.txt");

    printf("Top movie deleted from heap and removed from listFilm.txt\n");
}


void printFilmHeapSorted(FilmHeap *fh) {
    if (fh->size == 0) {
        printf("No films in heap.\n");
        return;
    }

    // Backup pointer to heap elements
    struct Film **backupHeap = malloc(sizeof(struct Film*) * fh->size);
    int backupSize = fh->size;
    for (int i = 0; i < backupSize; i++) {
        backupHeap[i] = fh->heap[i];
    }

    // Cetak semua elemen dari Max Heap tanpa merusak aslinya
    printf("\nTop Movie List (MAX Heap):\n");

    // Sort temporary copy of heap by rating descending
    for (int i = 0; i < backupSize - 1; i++) {
        for (int j = i + 1; j < backupSize; j++) {
            if (backupHeap[i]->rating < backupHeap[j]->rating) {
                struct Film *tmp = backupHeap[i];
                backupHeap[i] = backupHeap[j];
                backupHeap[j] = tmp;
            }
        }
    }

    for (int i = 0; i < backupSize; i++) {
        struct Film *f = backupHeap[i];
        printf("Title    : %s\n", f->filmTitle);
        printf("Genre    : %s\n", f->genre);
        printf("Year     : %d\n", f->tahun);
        printf("Rating   : %.1f\n", f->rating);
        printf("Age Limit: %s\n", f->batasUmur);
        printf("Duration : %d minutes\n\n", f->durasi);
    }

    free(backupHeap);  // bebaskan setelah selesai
}


void freeFilmHeap(FilmHeap *fh) {
    for (int i = 0; i < fh->size; i++) {
        if (fh->heap[i] != NULL) {
            free(fh->heap[i]);
        }
    }
    if (fh->heap != NULL) {
        free(fh->heap);
    }
    fh->heap = NULL;
    fh->size = 0;
    fh->capacity = 0;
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

// Seat & Ticket buying helpers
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

void loadFilmToHeap(FilmHeap *fh, const char *filename) {
    if (fh == NULL || filename == NULL) {
        printf("Parameter heap atau nama file tidak valid.\n");
        return;
    }

    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Gagal membuka file: %s\n", filename);
        return;
    }

    char line[256];
    int count = 0;

    while (fgets(line, sizeof(line), file)) {
        int id, tahun, durasi;
        char title[100], genre[100], batasUmur[10];
        float rating;

        if (sscanf(line, "%d#%99[^#]#%99[^#]#%d#%f#%9[^#]#%d",
                   &id, title, genre, &tahun, &rating, batasUmur, &durasi) == 7) {
            struct Film *newFilm = buatNode(id, title, genre, tahun, rating, batasUmur, durasi);
            insertFilmToHeap(fh, newFilm); // jangan di-free, heap yang pegang
            count++;
        }
    }

    fclose(file);
    printf("Total film dimuat ke heap: %d\n", count);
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

void prosesPembelianTiket(struct UserNode *currentUser, struct UserNode *head,
                          AppState *state, const char *bioskop,
                          const char *film, int rewardPoints)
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

// Main user menu
void userMenu(struct UserNode *currentUser, struct UserNode *head)
{
    int choice, pilihMovie, pilihList, pilihTheater, pilihList2;
    char selectedBioskop[50] = "-";
    char selectedFilm[100] = "-";
    Bioskop *rootBST = NULL;

    do
    {
        printf("\nWelcome to M-tix, %s!\n", currentUser->username);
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
            rootBST = buildBSTFromList(bioskopList);

            printf("\nMovie Theaters!\n");
            printf("1. Movie Theater List\n");
            printf("2. Insert New Movie Theater\n");
            printf("3. Delete Movie Theater\n");
            printf("4. Insertion Sort by ID (Descending)\n");
            printf("5. Search Movie Theater by Name\n");
            printf("6. Back\n");
            printf("Enter your choice: ");
            scanf("%d", &pilihTheater);

            if (pilihTheater == 1)
            {
                printf("\nMovie List by Cinema Name!\n");
                printf("1. Pre-Order\n");
                printf("2. In-Order\n");
                printf("3. Post-Order\n");
                printf("4. Back\n");
                printf("Enter your choice: ");
                scanf("%d", &pilihList);

                if (pilihList == 1)
                {
                    if (!rootBST) printf("No theaters in BST.\n");
                    else preOrderTraversal(rootBST);
                }
                else if (pilihList == 2)
                {
                    if (!rootBST) printf("No theaters in BST.\n");
                    else inOrderTraversal(rootBST);
                }
                else if (pilihList == 3)
                {
                    if (!rootBST) printf("No theaters in BST.\n");
                    else postOrderTraversal(rootBST);
                }
                else
                    printf("Back.\n");
            }
            else if (pilihTheater == 2)
            {
                int id;
                char nama[50], alamat[100], mall[50], telp[20];

                printf("Enter theater ID     : ");
                scanf("%d", &id);
                getchar();

                printf("Enter theater name   : ");
                fgets(nama, sizeof(nama), stdin);
                nama[strcspn(nama, "\n")] = 0;

                printf("Enter mall name      : ");
                fgets(mall, sizeof(mall), stdin);
                mall[strcspn(mall, "\n")] = 0;

                printf("Enter address        : ");
                fgets(alamat, sizeof(alamat), stdin);
                alamat[strcspn(alamat, "\n")] = 0;

                printf("Enter phone number   : ");
                fgets(telp, sizeof(telp), stdin);
                telp[strcspn(telp, "\n")] = 0;

                Bioskop *newNode = createBioskop(id, nama, mall, alamat, telp);
                rootBST = insertBioskopBST(rootBST, newNode);
                saveBioskopBST(rootBST);
                printf("Theater inserted and saved.\n");
            }
            else if (pilihTheater == 3)
            {
                char nama[50];
                getchar();
                printf("Enter theater name to delete: ");
                fgets(nama, sizeof(nama), stdin);
                nama[strcspn(nama, "\n")] = 0;
                rootBST = deleteBioskopBST(rootBST, nama);
                saveBioskopBST(rootBST);
                printf("If existed, theater deleted from BST.\n");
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
                    // Sort Descending by ID (insertion sort)
                    for (int i = 1; i < count; i++) {
                        Bioskop *key = arr[i];
                        int j = i - 1;
                        while (j >= 0 && arr[j]->bioskopID < key->bioskopID) {
                            arr[j + 1] = arr[j];
                            j--;
                        }
                        arr[j + 1] = key;
                    }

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

                Bioskop *found = searchBioskopBST(rootBST, namaBioskop);
                if (found)
                {
                    printf("Found!\n");
                    printf("ID: %d\nName: %s\nAddress: %s\nMall: %s\nPhone: %s\n",
                           found->bioskopID, found->bioskopName, found->bioskopAddress,
                           found->bioskopMall, found->numberPhone);
                    strcpy(selectedBioskop, found->bioskopName);
                    printf("Bioskop '%s' selected for ticket purchase.\n", selectedBioskop);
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
            freeBioskopBST(rootBST);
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
            printf("Enter your choice: ");
            scanf("%d", &pilihMovie);

            if (pilihMovie == 1) {
                FilmHeap filmHeap = {NULL, 0, 0};
                initFilmHeap(&filmHeap, 10);
                loadFilmToHeap(&filmHeap, "listFilm.txt");

                do {
            printf("\nTop Movie Rating!\n");
            printf("1. Top Movie List (Max Heap)\n");
            printf("2. Insert New Movie\n");
            printf("3. Delete Top Movie Data\n");
            printf("4. Back\n");
            printf("Enter your choice: ");
            scanf("%d", &pilihList2);

            if (pilihList2 == 1) {
                    printFilmHeapSorted(&filmHeap);
            } else if (pilihList2 == 2) {
                char title[100], genre[100], ageLimit[10];
                int year, durasi, filmID;
                float rating;
                getchar();
                printf("Enter film ID           : "); scanf("%d", &filmID); getchar();
                printf("Enter film title        : "); fgets(title, 100, stdin); title[strcspn(title, "\n")] = 0;
                printf("Enter genre             : "); fgets(genre, 100, stdin); genre[strcspn(genre, "\n")] = 0;
                printf("Enter year              : "); scanf("%d", &year);
                printf("Enter rating            : "); scanf("%f", &rating);
                printf("Enter age limit         : "); scanf("%s", ageLimit);
                printf("Enter duration (minutes): "); scanf("%d", &durasi);

                struct Film *newFilm = buatNode(filmID, title, genre, year, rating, ageLimit, durasi);
                insertFilmToHeap(&filmHeap, newFilm);

                FILE *file = fopen("listFilm.txt", "a");
                if (file) {
                    fprintf(file, "%d#%s#%s#%d#%.1f#%s#%d\n",
                            filmID, title, genre, year, rating, ageLimit, durasi);
                    fclose(file);
                    printf("Film inserted to heap and saved to file successfully.\n");
                } else {
                    printf("Film inserted to heap but failed to save to file.\n");
                }
            } else if (pilihList2 == 3) {
                deleteTopMovie(&filmHeap);
                printf("Top movie deleted from heap.\n");
            } else if (pilihList2 != 4) {
                printf("Invalid choice. Please try again.\n");
            }

        } while (pilihList2 != 4);

        freeFilmHeap(&filmHeap);
    }
            else if (pilihMovie == 2) {
                int filmCount = getFilmCount(filmList);
                if (filmCount == 0) {
                    printf("No films available.\n");
                } else {
                    struct Film* filmArray[filmCount];
                    linkedListToArray(filmList, filmArray);

                    mergeSortFilm(filmArray, 0, filmCount - 1);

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
                if (filmCount == 0) {
                    printf("No films available.\n");
                } else {
                    struct Film* filmArray[filmCount];
                    linkedListToArray(filmList, filmArray);

                    quickSort(filmArray, 0, filmCount - 1);

                    int idTarget;
                    printf("Enter the film ID to search: ");
                    scanf("%d", &idTarget);

                    struct Film* result = binarySearchFilm(filmArray, filmCount, idTarget);
                    if (result) {
                        printf("Found!\n");
                        printf("Film: %s (%d)\nGenre: %s\nRating: %.1f\n",
                            result->filmTitle, result->tahun, result->genre, result->rating);
                        strcpy(selectedFilm, result->filmTitle);
                        printf("Film '%s' selected for ticket purchase.\n", selectedFilm);
                    } else {
                        printf("Film not found.\n");
                    }
                }
            }
            else
            {
                printf("Back to main menu.\n");
            }

            freeFilmList(filmList);
            break;
        }
        case 4:
        {
            int rewardPoints = 50;
            if (strcmp(selectedBioskop, "-") == 0 || strcmp(selectedFilm, "-") == 0)
            {
                printf("Please select a theater and a movie first before purchasing a ticket.\n");
                break;
            }
            AppState appState = {currentUser->balance};
            prosesPembelianTiket(currentUser, head, &appState, selectedBioskop, selectedFilm, rewardPoints);
            break;
        }
        case 5:
            printf("Exiting...\n");
            return;
        default:
            printf("Invalid choice. Please try again\n");
            break;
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

// Implementations for signup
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

void seeAccount(struct UserNode *currentUser)
{
    printf("\n=== Your Account Information ===\n");
    printf("Email   : %s\n", currentUser->email);
    printf("Username: %s\n", currentUser->username);
    printf("Password: %s\n", currentUser->password);
    printf("Points  : %d\n", currentUser->points);
    printf("Balance : %d\n", currentUser->balance);
}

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
            printf("Thank you for using our M-Tix Program! Goodbye!\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);
    freeList(head);
    return 0;
}
