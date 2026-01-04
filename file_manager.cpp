#include <iostream>
#include <filesystem>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

namespace fs = std::filesystem;
using namespace std;

/* ---------------- LIST FILES ---------------- */
void listFiles(const string& path) {
    if (!fs::exists(path)) {
        cout << "Error: Path does not exist\n";
        return;
    }

    if (!fs::is_directory(path)) {
        cout << "Error: Path is not a directory\n";
        return;
    }

    try {
        cout << "\nFiles in directory:\n";
        for (const auto& entry : fs::directory_iterator(path)) {
            cout << entry.path().filename() << endl;
        }
    } catch (const fs::filesystem_error& e) {
        cout << "Filesystem error: " << e.what() << endl;
    }
}

/* ---------------- SEARCH FILE ---------------- */
void searchFile(const string& path, const string& filename) {
    if (!fs::exists(path)) {
        cout << "Error: Path does not exist\n";
        return;
    }

    try {
        for (const auto& entry : fs::recursive_directory_iterator(path)) {
            if (entry.path().filename() == filename) {
                cout << "File found at: " << entry.path() << endl;
                return;
            }
        }
        cout << "File not found\n";
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << endl;
    }
}

/* -------- SYSTEM CALL BASED FILE COPY -------- */
void copyFileSysCall(const string& src, const string& dest) {
    int srcFd = open(src.c_str(), O_RDONLY);
    if (srcFd < 0) {
        perror("Source file error");
        return;
    }

    int destFd = open(dest.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (destFd < 0) {
        perror("Destination file error");
        close(srcFd);
        return;
    }

    char buffer[1024];
    ssize_t bytesRead;

    while ((bytesRead = read(srcFd, buffer, sizeof(buffer))) > 0) {
        write(destFd, buffer, bytesRead);
    }

    close(srcFd);
    close(destFd);

    cout << "File copied successfully using system calls\n";
}

/* ---------------- DELETE FILE ---------------- */
void deleteFile(const string& file) {
    if (!fs::exists(file)) {
        cout << "Error: File does not exist\n";
        return;
    }

    if (fs::remove(file))
        cout << "File deleted successfully\n";
    else
        cout << "Failed to delete file\n";
}

/* ------------ SHOW FILE PERMISSIONS ----------- */
void showPermissions(const string& path) {
    struct stat fileStat;

    if (stat(path.c_str(), &fileStat) < 0) {
        perror("stat error");
        return;
    }

    cout << "Permissions: ";
    cout << ((fileStat.st_mode & S_IRUSR) ? "r" : "-");
    cout << ((fileStat.st_mode & S_IWUSR) ? "w" : "-");
    cout << ((fileStat.st_mode & S_IXUSR) ? "x" : "-");
    cout << endl;
}

/* ---------------- MAIN MENU ---------------- */
int main() {
    int choice;
    string path, file, src, dest;

    while (true) {
        cout << "\n========= FILE MANAGEMENT UTILITY =========\n";
        cout << "1. List Files\n";
        cout << "2. Search File\n";
        cout << "3. Copy File (System Calls)\n";
        cout << "4. Delete File\n";
        cout << "5. Show File Permissions\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter directory path: ";
                cin >> path;
                listFiles(path);
                break;

            case 2:
                cout << "Enter directory path: ";
                cin >> path;
                cout << "Enter filename: ";
                cin >> file;
                searchFile(path, file);
                break;

            case 3:
                cout << "Enter source file path: ";
                cin >> src;
                cout << "Enter destination file path: ";
                cin >> dest;
                copyFileSysCall(src, dest);
                break;

            case 4:
                cout << "Enter file path to delete: ";
                cin >> file;
                deleteFile(file);
                break;

            case 5:
                cout << "Enter file path: ";
                cin >> file;
                showPermissions(file);
                break;

            case 6:
                cout << "Exiting program...\n";
                exit(0);

            default:
                cout << "Invalid choice\n";
        }
    }

    return 0;
}

