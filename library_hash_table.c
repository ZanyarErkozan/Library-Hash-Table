/*
 * Student Name: [Zanyar Erkozan]
 * Student ID: [2584985]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Struct definitions mandated by the assignment PDF
typedef struct BorrowRecord {
    char borrowID[20];
    char bookTitle[200];
    char author[300];
    char borrowDate[20];
    struct BorrowRecord* next;
} BorrowRecord;

typedef struct {
    int studentID;
    char studentName[50];
    BorrowRecord* borrowList;
    int borrowCount;
} Student;

typedef struct {
    int isOccupied; // 0: empty, 1: filled
    Student student;
} HashEntry;

// --- PROTOTYPES (Keeping these exactly as requested in the template) ---
HashEntry* createHashTable(int size);
HashEntry* readBorrowings(FILE* inFile, HashEntry* table, int* sizePtr, int method);
HashEntry* addStudent(HashEntry* table, Student addedStudent, int* sizePtr, int method);
HashEntry* rehash(HashEntry* table, int* sizePtr, int method);
void printTable(HashEntry* table, int size);
void searchTable(HashEntry* table, int size, int studentID, int method);
void returnBook(HashEntry* table, int size, int studentID, char borrowID[], int method);

// --- MY HELPER FUNCTION PROTOTYPES ---
int is_prime(int n);
int get_next_prime(int n);
int calc_key_val(int id);
int find_pos(int key, int i, int sz, int method); // Changed 'mode' to 'method' for consistency
void add_book_node(Student* st, char* b_id, char* b_title, char* b_auth, char* b_date);

// --- MAIN FUNCTION (Restored to STRICT TEMPLATE format) ---
int main() {
    FILE* inFile = fopen("borrowed_books.txt", "r");
    if (!inFile) {
        printf("Error: Could not open borrowed_books.txt\n");
        return 1;
    }

    int method = 0;
    int tableSize = 11;

    printf("Select collision resolution technique:\n");
    printf("1. Linear Probing\n");
    printf("2. Quadratic Probing\n");
    printf("3. Double Hashing\n");
    printf("Enter your choice: ");
    scanf("%d", &method);

    while (method < 1 || method > 3) {
        printf("Invalid choice. Enter 1, 2, or 3: ");
        scanf("%d", &method);
    }

    HashEntry* table = createHashTable(tableSize);
    table = readBorrowings(inFile, table, &tableSize, method);
    fclose(inFile);

    int choice = -1;
    while (choice != 0) {
        printf("\n------ MENU ------\n");
        printf("1. Print Hash Table\n");
        printf("2. Search Student\n");
        printf("3. Return Book\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printTable(table, tableSize);
        } else if (choice == 2) {
            int sid;
            printf("Enter Student ID to search: ");
            scanf("%d", &sid);
            searchTable(table, tableSize, sid, method);
        } else if (choice == 3) {
            int sid;
            char borrowID[20];
            printf("Enter Student ID: ");
            scanf("%d", &sid);
            printf("Enter Borrow ID to return: ");
            scanf("%19s", borrowID);
            returnBook(table, tableSize, sid, borrowID, method);
        } else if (choice == 0) {
            printf("Exiting program...\n");
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    free(table);
    return 0;
}


// HELPER FUNCTIONS IMPLEMENTATION


// I implemented a simple loop to check if a number is prime.
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n == 2) return 1;

    // Checking numbers from 2 up to n/2
    for (int k = 2; k * k <= n; k++) {
        if (n % k == 0) return 0;
    }
    return 1;
}

// Finding the next prime for table resizing
int get_next_prime(int n) {
    if (n <= 1) return 2;
    while (!is_prime(n)) {
        n++;
    }
    return n;
}

// I calculate the key by multiplying digits as requested in the PDF.
// Note: If a digit is 0, I treat it as 1.
int calc_key_val(int id) {
    int res = 1;
    int temp = id;
    if (temp == 0) return 1;

    while (temp > 0) {
        int d = temp % 10;
        if (d == 0) d = 1; // Handling the zero case
        res *= d;
        temp /= 10;
    }
    return res;
}

// Calculating the index based on the chosen method.
int find_pos(int key, int i, int sz, int method) {
    int h1 = key % sz;
    int idx = 0;

    if (method == 1) {
        // Linear probing: f(i) = i
        idx = (h1 + i) % sz;
    } else if (method == 2) {
        // Quadratic probing: f(i) = i*i
        idx = (h1 + (i * i)) % sz;
    } else if (method == 3) {
        // Double hashing: f(i) = i * hash2(x)
        // hash2 is always 7 - (key % 7) according to the pdf
        int h2 = 7 - (key % 7);
        idx = (h1 + (i * h2)) % sz;
    }

    // Adjusting if result is negative (safe guard for C modulo)
    if (idx < 0) idx += sz;
    return idx;
}

// I insert the new book at the HEAD of the list (LIFO).
// I fixed the copying to ensure no buffer overflow happens (using defined sizes).
void add_book_node(Student* st, char* b_id, char* b_title, char* b_auth, char* b_date) {
    BorrowRecord* new_node = (BorrowRecord*)malloc(sizeof(BorrowRecord));

    int j = 0;

    // 1. Copy Borrow ID manually (limit 19 chars)
    j = 0;
    while(b_id[j] != '\0' && j < 19) {
        new_node->borrowID[j] = b_id[j];
        j++;
    }
    new_node->borrowID[j] = '\0';

    // 2. Copy Book Title manually (limit 199 chars)
    j = 0;
    while(b_title[j] != '\0' && j < 199) {
        new_node->bookTitle[j] = b_title[j];
        j++;
    }
    new_node->bookTitle[j] = '\0';

    // 3. Copy Author manually (limit 299 chars)
    j = 0;
    while(b_auth[j] != '\0' && j < 299) {
        new_node->author[j] = b_auth[j];
        j++;
    }
    new_node->author[j] = '\0';

    // 4. Copy Date manually (limit 19 chars)
    j = 0;
    while(b_date[j] != '\0' && j < 19) {
        new_node->borrowDate[j] = b_date[j];
        j++;
    }
    new_node->borrowDate[j] = '\0';

    // Linking the node at the beginning
    new_node->next = st->borrowList;
    st->borrowList = new_node;

    st->borrowCount++;
}


// TEMPLATE FUNCTIONS IMPLEMENTATION

HashEntry* createHashTable(int size) {
    HashEntry* ht = (HashEntry*)malloc(size * sizeof(HashEntry));
    if (!ht) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    // Initializing table to avoid garbage values
    for (int k = 0; k < size; k++) {
        ht[k].isOccupied = 0;
        ht[k].student.borrowList = NULL;
        ht[k].student.borrowCount = 0;
        ht[k].student.studentID = -1;
    }
    return ht;
}

HashEntry* readBorrowings(FILE* inFile, HashEntry* table, int* sizePtr, int method) {
    char line[1024];

    // Skipping the header line
    if (!fgets(line, sizeof(line), inFile)) return table;

    while (fgets(line, sizeof(line), inFile)) {
        // Removing newline char
        line[strcspn(line, "\r\n")] = 0;

        // Parsing fields manually using strtok
        char *id_str = strtok(line, ";");
        char *name_str = strtok(NULL, ";");
        char *bid_str = strtok(NULL, ";");
        char *title_str = strtok(NULL, ";");
        char *auth_str = strtok(NULL, ";");
        char *date_str = strtok(NULL, ";");

        // FIX 1: Checking ALL pointers to prevent crash if a field is missing
        if (!id_str || !name_str || !bid_str || !title_str || !auth_str || !date_str) {
            continue;
        }

        // Trimming leading spaces manually using while loops
        while(*name_str == ' ') name_str++;
        while(*bid_str == ' ') bid_str++;
        while(*title_str == ' ') title_str++;
        while(*auth_str == ' ') auth_str++;
        while(*date_str == ' ') date_str++;

        int s_id = atoi(id_str);
        int key_val = calc_key_val(s_id);
        int sz = *sizePtr;
        int target_idx = -1;

        // Checking if student exists using the selected hash method
        int i = 0;
        int curr_pos;
        while (i < sz) {
            curr_pos = find_pos(key_val, i, sz, method);
            if (table[curr_pos].isOccupied == 0) break; // Found empty slot, so student is new

            if (table[curr_pos].isOccupied == 1 && table[curr_pos].student.studentID == s_id) {
                target_idx = curr_pos;
                break;
            }
            i++;
        }

        if (target_idx != -1) {
            // Student exists, just adding the book
            add_book_node(&table[target_idx].student, bid_str, title_str, auth_str, date_str);
        } else {
            // New student, I create the struct
            Student tmp_s;
            tmp_s.studentID = s_id;

            // FIX 2: Manual copy for name with BOUNDARY CHECK (buffer overflow protection)
            // struct Student has studentName[50], so max index is 49.
            int k = 0;
            while(name_str[k] != '\0' && k < 49) {
                tmp_s.studentName[k] = name_str[k];
                k++;
            }
            tmp_s.studentName[k] = '\0';

            tmp_s.borrowList = NULL;
            tmp_s.borrowCount = 0;

            add_book_node(&tmp_s, bid_str, title_str, auth_str, date_str);

            // Insert into hash table
            table = addStudent(table, tmp_s, sizePtr, method);
        }
    }
    return table;
}

HashEntry* addStudent(HashEntry* table, Student addedStudent, int* sizePtr, int method) {
    int sz = *sizePtr;
    int key_val = calc_key_val(addedStudent.studentID);
    int i = 0;
    int pos;

    // Finding empty slot via probing
    while (i < sz) {
        pos = find_pos(key_val, i, sz, method);
        if (table[pos].isOccupied == 0) {
            table[pos].isOccupied = 1;
            table[pos].student = addedStudent;
            break;
        }
        i++;
    }

    // Print table status (Requirement: Print BEFORE rehash check)
    printf("\n%d (%s) has been added to the table, the hash table now can be seen below:\n", addedStudent.studentID, addedStudent.studentName);
    printTable(table, sz);

    // Calculate load factor
    int cnt = 0;
    for(int k=0; k<sz; k++) {
        if(table[k].isOccupied) cnt++;
    }

    // Check if rehash is needed ( > 0.5)
    if ((float)cnt / sz > 0.5) {
        table = rehash(table, sizePtr, method);
    }

    return table;
}

HashEntry* rehash(HashEntry* table, int* sizePtr, int method) {
    int old_sz = *sizePtr;
    int new_sz = get_next_prime(old_sz * 2); // Double and round to next prime

    printf("\nLoad factor exceeded 0.5 rehashing table from size %d to %d.\n", old_sz, new_sz);

    HashEntry* new_ht = createHashTable(new_sz);

    // Moving all students to the new table
    for (int k = 0; k < old_sz; k++) {
        if (table[k].isOccupied) {
            Student s = table[k].student;
            int key_val = calc_key_val(s.studentID);
            int i = 0;
            int pos;

            // Re-probing in new table
            while (i < new_sz) {
                pos = find_pos(key_val, i, new_sz, method);
                if (new_ht[pos].isOccupied == 0) {
                    // Deep copy of student data to new table
                    new_ht[pos].isOccupied = 1;
                    new_ht[pos].student.studentID = s.studentID;
                    new_ht[pos].student.borrowCount = s.borrowCount;
                    new_ht[pos].student.borrowList = s.borrowList;

                    // Copy name safely
                    int n_idx = 0;
                    while(s.studentName[n_idx] != '\0' && n_idx < 49) {
                        new_ht[pos].student.studentName[n_idx] = s.studentName[n_idx];
                        n_idx++;
                    }
                    new_ht[pos].student.studentName[n_idx] = '\0';

                    break;
                }
                i++;
            }
        }
    }

    free(table); // Destroy old table
    *sizePtr = new_sz;
    return new_ht;
}

void printTable(HashEntry* table, int size) {
    printf("%-13s %-15s %-24s %-11s\n", "Index", "StudentID", "Name", "BorrowCount");
    for (int i = 0; i < size; i++) {
        if (table[i].isOccupied) {
            printf("%-13d %-15d %-24s %-11d\n",
                i,
                table[i].student.studentID,
                table[i].student.studentName,
                table[i].student.borrowCount);
        } else {
            // Printing just the index for empty slots to match Sample Output exactly
            printf("%-13d\n", i);
        }
    }
}

void searchTable(HashEntry* table, int size, int studentID, int method) {
    int key_val = calc_key_val(studentID);
    int i = 0;
    int pos;
    int is_found = 0;

    // Search using hashing (Linear search forbidden)
    while (i < size) {
        if (is_found == 0) {
            pos = find_pos(key_val, i, size, method);

            if (table[pos].isOccupied == 0) break; // Not found, chain broken

            if (table[pos].student.studentID == studentID) {
                is_found = 1;
                printf("\nStudent ID: %d\n", table[pos].student.studentID);
                printf("Student Name: %s\n", table[pos].student.studentName);
                printf("Number of Borrowed Books: %d\n\n", table[pos].student.borrowCount);

                BorrowRecord* curr = table[pos].student.borrowList;
                while(curr != NULL) {
                    printf("Borrow ID: %s\n", curr->borrowID);
                    printf("Title: %s\n", curr->bookTitle);
                    printf("Author(s): %s\n", curr->author);
                    printf("Borrow Date: %s\n\n", curr->borrowDate);
                    curr = curr->next;
                }
                break;
            }
        }
        i++;
    }

    if (is_found == 0) {
        printf("Student %d not found.\n", studentID);
    }
}

void returnBook(HashEntry* table, int size, int studentID, char borrowID[], int method) {
    int key_val = calc_key_val(studentID);
    int i = 0;
    int pos;
    int s_found = 0;

    // Locating student via hashing
    while (i < size) {
        pos = find_pos(key_val, i, size, method);

        if (table[pos].isOccupied == 0) break;

        if (table[pos].student.studentID == studentID) {
            s_found = 1;
            BorrowRecord* curr = table[pos].student.borrowList;
            BorrowRecord* prev = NULL;
            int deleted = 0;

            // Searching linked list to delete
            while (curr != NULL) {
                // FIX 3: Robust manual string comparison
                // Check if borrowID matches manually but safely
                int match = 1;
                int x = 0;
                while(1) {
                    if(curr->borrowID[x] != borrowID[x]) {
                        match = 0; // characters mismatch
                        break;
                    }
                    if(curr->borrowID[x] == '\0') {
                        break; // end of both strings (since they are equal so far)
                    }
                    x++;
                }

                if (match == 1) {
                    deleted = 1;
                    if (prev == NULL) {
                        // Removing head
                        table[pos].student.borrowList = curr->next;
                    } else {
                        // Removing from middle or end
                        prev->next = curr->next;
                    }
                    free(curr);
                    table[pos].student.borrowCount--;
                    printf("Borrow ID %s removed for Student %d.\n", borrowID, studentID);
                    break;
                }
                prev = curr;
                curr = curr->next;
            }

            if (!deleted) {
                printf("Borrow ID %s not found for Student %d.\n", borrowID, studentID);
            }
            break;
        }
        i++;
    }

    if (!s_found) {
        printf("Student %d not found.\n", studentID);
    }
}
//finish