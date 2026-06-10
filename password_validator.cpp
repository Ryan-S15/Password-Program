#include <iostream>
#include <string>
#include <cctype>

using namespace std;

bool isValidPassword(const string& password) {
    // Check length constraints
    if (password.length() < 8 || password.length() > 20) {
        return false;
    }
    
    // Check for at least one digit
    bool hasDigit = false;
    // Check for at least one uppercase letter
    bool hasUppercase = false;
    // Check for at least one lowercase letter
    bool hasLowercase = false;
    
    for (char c : password) {
        if (isdigit(c)) {
            hasDigit = true;
        }
        if (isupper(c)) {
            hasUppercase = true;
        }
        if (islower(c)) {
            hasLowercase = true;
        }
    }
    
    // Password is valid if it meets all requirements
    return hasDigit && hasUppercase && hasLowercase;
}

void printRequirements() {
    cout << "\nPassword Requirements:\n";
    cout << "  - Minimum 8 characters, Maximum 20 characters\n";
    cout << "  - At least one number (0-9)\n";
    cout << "  - At least one uppercase letter (A-Z)\n";
    cout << "  - At least one lowercase letter (a-z)\n\n";
}

int main() {
    const int MAX_ATTEMPTS = 3;
    string password;
    int attempts = 0;
    
    cout << "=== Password Validator ===\n";
    printRequirements();
    
    while (attempts < MAX_ATTEMPTS) {
        attempts++;
        cout << "Attempt " << attempts << " of " << MAX_ATTEMPTS << "\n";
        cout << "Enter your password: ";
        getline(cin, password);
        
        if (isValidPassword(password)) {
            cout << "\n✓ Password accepted! You have successfully set your password.\n";
            return 0;
        } else {
            cout << "✗ Invalid password. ";
            
            // Provide specific feedback
            if (password.length() < 8 || password.length() > 20) {
                cout << "Password must be between 8 and 20 characters.\n";
            } else {
                if (!any_of(password.begin(), password.end(), ::isdigit)) {
                    cout << "Missing at least one number.\n";
                }
                if (!any_of(password.begin(), password.end(), ::isupper)) {
                    cout << "Missing at least one uppercase letter.\n";
                }
                if (!any_of(password.begin(), password.end(), ::islower)) {
                    cout << "Missing at least one lowercase letter.\n";
                }
            }
            
            if (attempts < MAX_ATTEMPTS) {
                cout << "\n";
            }
        }
    }
    
    cout << "\n✗ Maximum attempts exceeded. Access denied.\n";
    return 1;
}
