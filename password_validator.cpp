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
    const int MAX_CONFIRMATION_ATTEMPTS = 3;
    string password;
    
    cout << "=== Password Validator ===\n";
    printRequirements();
    
    // Unlimited attempts to create a valid password
    while (true) {
        cout << "Enter your password: ";
        getline(cin, password);
        
        if (isValidPassword(password)) {
            cout << "\n✓ Password is valid!\n";
            break;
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
            cout << "\n";
        }
    }
    
    // Confirmation phase: 3 attempts to retype the password correctly
    cout << "\nPlease retype your password to confirm:\n";
    int confirmAttempts = 0;
    
    while (confirmAttempts < MAX_CONFIRMATION_ATTEMPTS) {
        confirmAttempts++;
        cout << "Attempt " << confirmAttempts << " of " << MAX_CONFIRMATION_ATTEMPTS << "\n";
        cout << "Confirm your password: ";
        string confirmPassword;
        getline(cin, confirmPassword);
        
        if (confirmPassword == password) {
            cout << "\n✓ Password confirmed! You have successfully set your password.\n";
            return 0;
        } else {
            cout << "✗ Passwords do not match.\n";
            
            if (confirmAttempts < MAX_CONFIRMATION_ATTEMPTS) {
                cout << "\n";
            }
        }
    }
    
    cout << "\n✗ Maximum confirmation attempts exceeded. Access denied.\n";
    return 1;
}
