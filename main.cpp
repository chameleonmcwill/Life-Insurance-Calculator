//
// Created by mcwil on 10/6/2026.
//

#include "MortalityTable.h"
#include "Annuity.h"
#include "TermLife.h"
#include "WholeLife.h"
#include "Policy.h"
#include "Policyholder.h"
#include "Portfolio.h"
#include "Sex.h"
#include <cmath>
#include <iomanip>

#include <iostream>

using namespace std;

/**
 * Function to validate user input to only accept strict integers
 * Any other input will reprompt the user to enter a valid choice.
 * @param value The input from the user
 */
void validateIntegerInput(int& value);

/**
 * Function to only accept strict integer input within given bounds.
 * Any non-integer input will reprompt the user, as well as any integer outside of the given bounds.
 * @param value The input from the user
 * @param lower Lower boundary
 * @param upper Upper boundary
 */
void boundedIntegerInput(int& value, int lower, int upper);

/**
 * Function to get a double value from the user given a prompt
 * @param prompt The prompt you want the user to respond to with a double
 * @param value The variable you want the double to be stored in
 */
void readDouble(const std::string& prompt, double& value);

int main() {

    Portfolio portfolio;

    cout << "=============================" << endl;
    cout << "Life Insurance Policy Manager" << endl;
    cout << "=============================" << endl << endl;

    while (true)
    {
        int choice = 0;
        cout << "1. Add a policy" << endl;
        cout << "2. List all policies" << endl;
        cout << "3. View a policy's premiums" << endl;
        cout << "4. View a policy's reserve at year t" << endl;
        cout << "5. View portfolio totals at year t" << endl;
        cout << "6. Remove a policy" << endl;
        cout << "7. Save portfolio to file" << endl;
        cout << "8. Load portfolio from file" << endl;
        cout << "9. Export valuation report" << endl;
        cout << "10. Quit" << endl;

        boundedIntegerInput(choice, 1, 10);

        if (choice == 10) // Quit
        {
            break;
        }

        if (choice == 1) // Add a policy
        {
            cout << "Choose a policy type:" << endl;
            cout << "1. Term Life" << endl;
            cout << "2. Whole Life" << endl;
            cout << "3. Annuity" << endl;

            int type = 0;
            boundedIntegerInput(type, 1, 3);

            string name;
            while (true)
            {
                cout << "Enter the policyholder's name: " << endl;
                getline(cin, name);
                if (!name.empty() && name.find(',') == string::npos)
                    break;
                cout << "Name can't be empty or contain commas." << endl;
            }

            int age = 0, sexChoice = 0;
            cout << "Enter the policyholder's age: " << endl;
            validateIntegerInput(age);
            cout << "Enter the policyholder's sex (1 = Male, 2 = Female): " << endl;
            boundedIntegerInput(sexChoice, 1, 2);
            auto sex = Sex::Male;
            sexFromInt(sexChoice, sex);

            // Policy details we will collect from the user
            double faceAmount = 0, interestRate = 0;
            int term = 0, premiumYears = 0;

            // Get policy details based on which policy type the user selected

            // ALl policies have a face amount and interest rate
            readDouble("Enter the face amount: ", faceAmount);
            readDouble("Enter the interest rate as a decimal (e.g. 0.04 for 4%): ", interestRate);

            // term life and annuity choose a term
            if (type != 2)
            {
                cout << "Enter the term in years: " << endl;
                validateIntegerInput(term);
            }
            // term life and whole life choose premium years
            if (type != 3)
            {
                cout << "Enter the number of years premiums are paid: " << endl;
                validateIntegerInput(premiumYears);
            }

            // The constructors reject invalid values (age/term past the table, bad rate, etc.),
            // so catch the exception and report it instead of crashing.
            try
            {
                Policyholder holder(name, age, sex);
                unique_ptr<Policy> policy;

                if (type == 1)
                    policy = make_unique<TermLife>(portfolio.getNextId(), holder, faceAmount, interestRate, term, premiumYears);
                else if (type == 2)
                    policy = make_unique<WholeLife>(portfolio.getNextId(), holder, faceAmount, interestRate, premiumYears);
                else
                    policy = make_unique<Annuity>(portfolio.getNextId(), holder, faceAmount, interestRate, term);

                portfolio.addPolicy(std::move(policy));
                cout << "Policy added." << endl;
            }
        catch (const exception& e)
        {
            cout << "Could not add policy: " << e.what() << endl;
        }
        }
        else if (choice == 2) // List all policies
        {
            if (portfolio.getPolicies().empty())
            {
                cout << "No policies in the portfolio yet." << endl;
            }
            for (auto& policy : portfolio.getPolicies())
            {
                cout << policy->describe() << endl << endl;
                policy -> projection("C:/Users/mcwil/OneDrive/.CS2300/Module 3/M3OEP-crmcwill/graphs/test.csv");
            }
        } else if (choice == 3) // View a policy's premiums
        {
            int id = 0;
            cout << "Enter the policy ID: " << endl;
            validateIntegerInput(id);
            cout << portfolio.getPolicy(id) -> describe() << endl;
        } else if (choice == 4) // View a policy's reserve at year t
        {
            int id = 0, t = 0;
            cout << "Enter the policy ID: " << endl;
            validateIntegerInput(id);

            const Policy* policy = portfolio.getPolicy(id);
            if (policy == nullptr)
            {
                cout << "No policy with ID " << id << " exists." << endl;
            }
            else
            {
                // reserve(t) is only defined from 0 up to the policy's term
                cout << "Enter t (0 to " << policy->getTerm() << "): " << endl;
                boundedIntegerInput(t, 0, policy->getTerm());
                cout << fixed << setprecision(2);
                cout << "The reserve at year " << t << " is: $" << policy->reserve(t) << endl;
            }
        } else if (choice == 5) // View portfolio totals at year t
        {
            if (portfolio.getPolicies().empty())
            {
                cout << "No policies in the portfolio yet." << endl;
            }
            else
            {
                int t = 0;
                cout << "Enter the policy year (0 or higher): " << endl;
                boundedIntegerInput(t, 0, INT_MAX);
                cout << fixed << setprecision(2);
                cout << "Total single premiums: $" << portfolio.totalSinglePremium() << endl;
                cout << "Total reserve at year " << t << ": $" << portfolio.totalReserve(t) << endl;
            }
        } else if (choice == 6) // Remove a policy
        {
            int id = 0;
            cout << "Enter the policy ID: " << endl;
            validateIntegerInput(id);
            if (portfolio.removePolicy(id))
                cout << "Policy removed." << endl;
            else
                cout << "Failed to remove policy." << endl;
        } else if (choice == 7) // Save portfolio to a file
        {
            string filepath;
            cout << "Enter the file path: " << endl;
            getline(std::cin, filepath);
            if (portfolio.savePortfolio(filepath))
                cout << "Portfolio saved to " << filepath << endl;
            else
                cout << "Failed to save portfolio. Maybe try another filepath." << endl;
        } else if (choice == 8) // Load portfolio from a file
        {
            string filepath, errorMessage;
            cout << "Enter the file path: " << endl;
            getline(cin, filepath);
            if (portfolio.loadPortfolio(filepath, errorMessage))
                cout << "Successfully loaded portfolio." << endl;
            else
                cout << "Failed to load portfolio: " << errorMessage << endl;
        } else if (choice == 9) // Export valuation report
        {
            int t = 0;
            string filepath;
            cout << "Enter the file path: " << endl;
            getline(std::cin, filepath);
            cout << "Enter year t: " << endl;
            validateIntegerInput(t);
            if (portfolio.exportReport(filepath, t))
                cout << "Reported successfully exported." << endl;
            else
                cout << "Failed to export report." << endl;

        }

        // 1. Define the R executable and script location
        // Note: If 'Rscript' is not in your system PATH, use the full absolute path
        std::string rscript_executable = "Rscript";
        std::string script_path = "plot_policy.R";

        // 2. Define arguments you want to pass to the R script
        std::string arg1 = "test.csv"; // CSV
        std::string arg2 = "graphs"; // Output folder
        std::string arg3 = "Test1"; // name

        // 3. Construct the command string safely with quotes to handle potential spaces
        std::stringstream command;
        command << rscript_executable << " \"" << script_path << "\" \"" << arg1 << "\" \"" << arg2 << "\" \"" << arg3 << "\"";

        std::string command1 = "Rscript plot_policy.R test.csv graphs \"Test\"";
        std::string full_command = command.str();
        std::cout << "Executing command: " << command1 << std::endl;

        // 4. Call the operating system shell to run the script
        int return_code = std::system(full_command.c_str());
        //std::system(full_command.c_str());
        if (return_code == 0) {
            std::cout << "R script executed successfully." << std::endl;
        } else {
            std::cerr << "Error: R script execution failed with code " << return_code << std::endl;
        }

    }

}

void validateIntegerInput(int& value)
{
    char input[100];
    char extra[100];

    while (fgets(input, sizeof(input), stdin)) {
        extra[0] = '\0';
        int matched = sscanf(input, "%d%s", &value, extra);

        if (matched == 1)
            break;
        cout << "Invalid input. Please enter a number from the list." << endl;
    }
};


void boundedIntegerInput(int& value, int lower, int upper)
{
    while (true)
    {
        validateIntegerInput(value);
        if (value >= lower && value <= upper)
            break;
        cout << "Invalid input. Please enter a number from the list." << endl;
    }
}



void readDouble(const std::string& prompt, double& value) {
    std::string input;

    while (true)
    {
        std::cout << prompt;

        if (!std::getline(std::cin, input))
        {
            // input stream closed (e.g. Ctrl+Z / Ctrl+D): avoid looping forever
            throw std::runtime_error("Input stream closed");
        }

        try
        {
            std::size_t pos = 0;
            const double parsed = std::stod(input, &pos);

            // allow trailing spaces, but reject junk like "5abc"
            while (pos < input.size() && std::isspace(static_cast<unsigned char>(input[pos])))
            {
                ++pos;
            }
            if (pos != input.size())
            {
                throw std::invalid_argument("trailing characters");
            }

            // stod accepts "nan" and "inf"; reject them
            if (!std::isfinite(parsed))
            {
                throw std::invalid_argument("not a finite number");
            }

            value = parsed;   // only assigned once the input is fully valid
            return;
        }
        catch (const std::exception&)
        {
            // thrown by stod (invalid_argument / out_of_range) or by the checks above
            std::cout << "Invalid input. Please enter a number.\n";
        }
    }
}