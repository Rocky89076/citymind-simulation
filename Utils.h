#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <sstream>
#include <iostream>
#include <cstdlib>

using namespace std;

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

class Utils {
public:
    /**
     * [FUNCTION PURPOSE]
     * Manual string trimming - removes whitespace from both ends.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is string length
     * Space Complexity: O(n) - Returns new string
     */
    static string trim(const string& str) {
        if (str.length() == 0) return str;
        
        int first = 0;
        int last = static_cast<int>(str.length() - 1);
        
        // Find first non-whitespace (handles space, tab, newline, carriage return)
        while (first < str.length() && 
               (str[first] == ' ' || str[first] == '\t' || str[first] == '\n' || str[first] == '\r')) {
            first++;
        }
        
        // Find last non-whitespace
        while (last >= 0 && 
               (str[last] == ' ' || str[last] == '\t' || str[last] == '\n' || str[last] == '\r')) {
            last--;
        }
        
        if (first <= last) {
            return str.substr(first, last - first + 1);
        }
        return "";
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Manual case conversion to uppercase (ASCII only).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is string length
     * Space Complexity: O(n) - Returns new string
     */
    static string toUpper(const string& s) {
        string result = "";
        for (int i = 0; i < s.length(); i++) {
            char c = s[i];
            // Convert lowercase ASCII to uppercase
            if (c >= 'a' && c <= 'z') {
                result += (char)(c - 'a' + 'A');
            } else {
                result += c;
            }
        }
        return result;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Validates if a string represents a valid integer after trimming whitespace.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is string length
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * str: String to validate
     * 
     * [RETURNS]
     * true if string is valid integer, false otherwise
     */
    static bool isValidInt(string str) {
        str = trim(str);
        if (str.length() == 0) return false;
        int i = 0;
        if (str[0] == '-') {
            if (str.length() == 1) return false;
            i = 1;
        }
        while (i < str.length()) {
            if (str[i] < '0' || str[i] > '9') return false;
            i++;
        }
        return true;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Validates if a string represents a valid double after trimming whitespace.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is string length
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * str: String to validate
     * 
     * [RETURNS]
     * true if string is valid double, false otherwise
     */
    static bool isValidDouble(string str) {
        str = trim(str);
        if (str.length() == 0) return false;
        int i = 0;
        bool decimalFound = false;
        
        if (str[0] == '-') {
            if (str.length() == 1) return false;
            i = 1;
        }
        
        while (i < str.length()) {
            if (str[i] == '.') {
                if (decimalFound) return false; // Multiple decimals
                decimalFound = true;
                if (i == str.length() - 1) return false; // Decimal at end
            } else if (str[i] < '0' || str[i] > '9') {
                return false;
            }
            i++;
        }
        return true;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Converts string to integer with validation and overflow checking.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is string length
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * str: String to convert (automatically trimmed)
     * 
     * [RETURNS]
     * Integer value, or 0 if conversion fails
     */
    static int stringToInt(string str) {
        str = trim(str);
        if (!isValidInt(str)) {
            cerr << "Warning: Invalid integer format: '" << str << "'. Using 0." << endl;
            return 0;
        }
        
        int result = 0;
        int sign = 1;
        int i = 0;
        
        // Handle negative sign
        if (str.length() > 0 && str[0] == '-') {
            sign = -1;
            i = 1;
        }
        
        // Convert each digit
        while (i < str.length()) {
            if (str[i] >= '0' && str[i] <= '9') {
                // Check for overflow
                if (result > 214748364 || (result == 214748364 && str[i] > '7')) {
                    cerr << "Warning: Integer overflow for: '" << str << "'. Using 0." << endl;
                    return 0;
                }
                result = result * 10 + (str[i] - '0');
            }
            i++;
        }
        
        return result * sign;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Converts string to double with validation.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is string length
     * Space Complexity: O(1) - Only uses local variables
     * 
     * [PARAMETERS]
     * str: String to convert (automatically trimmed)
     * 
     * [RETURNS]
     * Double value, or 0.0 if conversion fails
     */
    static double stringToDouble(string str) {
        str = trim(str);
        if (!isValidDouble(str)) {
            cerr << "Warning: Invalid double format: '" << str << "'. Using 0.0." << endl;
            return 0.0;
        }
        
        double result = 0.0;
        double sign = 1.0;
        int i = 0;
        double decimalPlace = 0.1;
        
        // Handle negative sign
        if (str.length() > 0 && str[0] == '-') {
            sign = -1.0;
            i = 1;
        }
        
        // Convert integer part
        while (i < str.length() && str[i] != '.') {
            if (str[i] >= '0' && str[i] <= '9') {
                result = result * 10.0 + (str[i] - '0');
            }
            i++;
        }
        
        // Convert decimal part
        if (i < str.length() && str[i] == '.') {
            i++;
            while (i < str.length()) {
                if (str[i] >= '0' && str[i] <= '9') {
                    result = result + (str[i] - '0') * decimalPlace;
                    decimalPlace *= 0.1;
                }
                i++;
            }
        }
        
        return result * sign;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Parses CSV line handling quoted fields with commas and whitespace trimming.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is line length
     * Space Complexity: O(1) - Fills provided array
     * 
     * [PARAMETERS]
     * line: CSV line to parse
     * fields: Pre-allocated array to store parsed fields
     * maxFields: Maximum number of fields to parse
     * 
     * [RETURNS]
     * Number of fields successfully parsed
     */
    static int parseCSVLine(string line, string* fields, int maxFields) {
        if (line.length() == 0) {
            for (int i = 0; i < maxFields; i++) fields[i] = "";
            return 0;
        }
        
        // Maximum field length to prevent "string too long" errors
        const size_t MAX_FIELD_LENGTH = 1000;
        
        int index = 0;
        int i = 0;
        bool insideQuotes = false;
        string currentField = "";
        
        while (i < line.length() && index < maxFields) {
            char c = line[i];
            
            if (c == '"') {
                insideQuotes = !insideQuotes;
            } else if (c == ',' && !insideQuotes) {
                // End of field (comma outside quotes)
                // Trim whitespace
                if (currentField.length() > 0) {
                    // Check if field is too long before processing
                    if (currentField.length() > MAX_FIELD_LENGTH) {
                        cerr << "Warning: Field exceeds maximum length (" << MAX_FIELD_LENGTH << " characters). Truncating." << endl;
                        currentField = currentField.substr(0, MAX_FIELD_LENGTH);
                    }
                    
                    int first = 0;
                    int last = static_cast<int>(currentField.length() - 1);
                    
                    while (first < currentField.length() && 
                           (currentField[first] == ' ' || currentField[first] == '\t')) {
                        first++;
                    }
                    
                    while (last >= 0 && 
                           (currentField[last] == ' ' || currentField[last] == '\t')) {
                        last--;
                    }
                    
                    if (first <= last) {
                        // Ensure substr parameters are valid
                        size_t substrLen = static_cast<size_t>(last - first + 1);
                        if (substrLen > MAX_FIELD_LENGTH) {
                            substrLen = MAX_FIELD_LENGTH;
                        }
                        // Use trim function for proper sanitization
                        fields[index++] = trim(currentField.substr(first, substrLen));
                    } else {
                        fields[index++] = "";
                    }
                } else {
                    fields[index++] = "";
                }
                currentField = "";
            } else {
                // Prevent currentField from growing unbounded
                if (currentField.length() < MAX_FIELD_LENGTH) {
                    currentField += c;
                } else {
                    // Field is too long, skip remaining characters until next comma
                    cerr << "Warning: Field exceeds maximum length. Truncating." << endl;
                }
            }
            i++;
        }
        
        // Handle last field (no trailing comma)
        if (index < maxFields && currentField.length() > 0) {
            // Check if field is too long before processing
            if (currentField.length() > MAX_FIELD_LENGTH) {
                cerr << "Warning: Last field exceeds maximum length (" << MAX_FIELD_LENGTH << " characters). Truncating." << endl;
                currentField = currentField.substr(0, MAX_FIELD_LENGTH);
            }
            // Use trim function for proper sanitization
            fields[index++] = trim(currentField);
        } else if (index < maxFields) {
            fields[index++] = "";
        }
        
        // Fill remaining fields with empty strings
        while (index < maxFields) {
            fields[index++] = "";
        }
        
        // Check for unclosed quotes (malformed CSV)
        if (insideQuotes) {
            cerr << "Warning: Unclosed quotes in CSV line. Line may be malformed." << endl;
        }
        
        return index;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Calculate simple similarity score between two strings (0.0 to 1.0).
     * Higher score means more similar. Handles typos by checking character matches.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n*m) where n and m are string lengths
     * Space Complexity: O(1) - Only uses local variables
     */
    static double calculateSimilarity(const string& str1, const string& str2) {
        if (str1.length() == 0 && str2.length() == 0) return 1.0;
        if (str1.length() == 0 || str2.length() == 0) return 0.0;
        
        string s1 = toUpper(str1);
        string s2 = toUpper(str2);
        
        // Exact match
        if (s1 == s2) return 1.0;
        
        // Check if one contains the other (strong match)
        if (s1.find(s2) != string::npos || s2.find(s1) != string::npos) {
            int minLen = static_cast<int>((s1.length() < s2.length()) ? s1.length() : s2.length());
            int maxLen = static_cast<int>((s1.length() > s2.length()) ? s1.length() : s2.length());
            return (double)minLen / maxLen * 0.9; // Slightly less than 1.0 for substring match
        }
        
        // Calculate character matching score
        int matches = 0;
        int maxLen = static_cast<int>((s1.length() > s2.length()) ? s1.length() : s2.length());
        int minLen = static_cast<int>((s1.length() < s2.length()) ? s1.length() : s2.length());
        
        // Check prefix match
        int prefixMatch = 0;
        for (int i = 0; i < minLen && i < 10; i++) { // Check first 10 chars
            if (s1[i] == s2[i]) {
                prefixMatch++;
            } else {
                break;
            }
        }
        
        // Check character frequency
        int charMatches = 0;
        for (int i = 0; i < s1.length(); i++) {
            for (int j = 0; j < s2.length(); j++) {
                if (s1[i] == s2[j]) {
                    charMatches++;
                    break;
                }
            }
        }
        
        // Weighted score: prefix match (40%), character matches (40%), length similarity (20%)
        double prefixScore = (double)prefixMatch / maxLen * 0.4;
        double charScore = (double)charMatches / maxLen * 0.4;
        double lengthScore = (double)minLen / maxLen * 0.2;
        
        return prefixScore + charScore + lengthScore;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Find best matching string from a list based on similarity score.
     * Returns the index of the best match and its similarity score.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n*m) where n is list size, m is average string length
     * Space Complexity: O(1)
     */
    static int findBestMatch(const string& query, const string* list, int listSize, double& bestScore) {
        if (listSize <= 0) return -1;
        
        bestScore = 0.0;
        int bestIndex = -1;
        string normalizedQuery = toUpper(query);
        
        for (int i = 0; i < listSize; i++) {
            double score = calculateSimilarity(normalizedQuery, list[i]);
            if (score > bestScore) {
                bestScore = score;
                bestIndex = i;
            }
        }
        
        // Only return if similarity is above threshold (0.5 = 50% similar)
        if (bestScore >= 0.5) {
            return bestIndex;
        }
        return -1;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Clear console screen (cross-platform).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     */
    static void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Pause console and wait for user input.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     */
    static void pause(const string& message = "Press Enter to continue...") {
        cout << "\n" << message;
        string dummy;
        getline(cin, dummy);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Print a separator line with custom character and width.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is width
     * Space Complexity: O(1)
     */
    static void printSeparator(char ch = '=', int width = 60) {
        for (int i = 0; i < width; i++) {
            cout << ch;
        }
        cout << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Print a centered text with borders.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     */
    static void printCentered(const string& text, int width = 60, char border = '|') {
        int textLen = static_cast<int>(text.length());
        int padding = (width - textLen - 2) / 2;
        cout << border;
        for (int i = 0; i < padding; i++) cout << " ";
        cout << text;
        for (int i = 0; i < width - textLen - padding - 2; i++) cout << " ";
        cout << border << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Print a boxed title with borders.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     */
    static void printBoxedTitle(const string& title, int width = 60) {
        printSeparator('=', width);
        printCentered(title, width);
        printSeparator('=', width);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Get confirmation from user (Y/N).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     */
    static bool getConfirmation(const string& message) {
        string input;
        cout << message << " (Y/N): ";
        getline(cin, input);
        input = trim(toUpper(input));
        return (input == "Y" || input == "YES");
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Print a progress bar (simple text-based).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     */
    static void printProgress(int current, int total, const string& label = "") {
        if (total <= 0) return;
        int percentage = (current * 100) / total;
        int barWidth = 30;
        int filled = (percentage * barWidth) / 100;
        
        cout << "\r" << label << " [";
        for (int i = 0; i < filled; i++) cout << "#";
        for (int i = filled; i < barWidth; i++) cout << " ";
        cout << "] " << percentage << "%";
        cout.flush();
        
        if (current >= total) cout << endl;
    }
};

#endif // UTILS_H
