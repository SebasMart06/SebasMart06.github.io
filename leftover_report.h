#ifndef LEFTOVER_REPORT_H_
#define LEFTOVER_REPORT_H_

// Please fill in below.
// Your Name: <Your name>
// Section Number: <Your section number> (e.g. CPSC 121L-01)
// Date: <Date>
// Email: <Your csu.fullerton.edu email>
// GitHub Username: <Your GitHub username>

#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include "leftover_record.h"

class LeftoverReport {
  // ======================= YOUR CODE HERE =======================
  // Write the LeftoverReport class here. Refer to your class design for the
  // member variables, constructors, and member functions needed.
  //
  // Note: mark functions that do not modify the member variables
  // as const, by writing `const` after the parameter list.
  // Pass objects by const reference when appropriate.
  // Remember that std::string is an object!
  // ===============================================================
 public:
  // Constructor
  LeftoverReport(const std::vector<LeftoverRecord> &leftover_records)
      : leftover_records_(leftover_records),
        total_cost_of_leftovers_(0.0) {

    std::unordered_map<std::string, int> food_counts;
    std::unordered_map<std::string, double> meal_costs;
    std::unordered_map<std::string, int> reason_counts;
    std::unordered_map<std::string, int> disposal_counts;

    for (const auto &record : leftover_records_) {
      food_counts[record.GetFoodName()]++;
      meal_costs[record.GetMeal()] += record.GetCost();
      reason_counts[record.GetLeftoverReason()]++;
      disposal_counts[record.GetDisposalMechanism()]++;
      total_cost_of_leftovers_ += record.GetCost();
    }

    // Find most common leftover(s)
    int max_food = 0;
    for (const auto &pair : food_counts) {
      if (pair.second > max_food) {
        max_food = pair.second;
        most_common_leftover_ = {pair.first};
      } else if (pair.second == max_food) {
        most_common_leftover_.push_back(pair.first);
      }
    }

    // Find most costly meals
    double max_cost = 0.0;
    for (const auto &pair : meal_costs) {
      if (pair.second > max_cost) {
        max_cost = pair.second;
        most_costly_leftover_producing_meals_ = {pair.first};
      } else if (pair.second == max_cost) {
        most_costly_leftover_producing_meals_.push_back(pair.first);
      }
    }

    // Most common leftover reasons
    int max_reason = 0;
    for (const auto &pair : reason_counts) {
      if (pair.second > max_reason) {
        max_reason = pair.second;
        most_common_leftover_reasons_ = {pair.first};
      } else if (pair.second == max_reason) {
        most_common_leftover_reasons_.push_back(pair.first);
      }
    }

    // Most common disposal mechanisms
    int max_disposal = 0;
    for (const auto &pair : disposal_counts) {
      if (pair.second > max_disposal) {
        max_disposal = pair.second;
        most_common_disposal_mechanisms_ = {pair.first};
      } else if (pair.second == max_disposal) {
        most_common_disposal_mechanisms_.push_back(pair.first);
      }
    }

    // Suggested strategies
    //Buy less food, Cook small servings, Recycle left overs, Donate before the expiration

    if (!most_common_leftover_reasons_.empty()) {
      for (const std::string& reason : most_common_leftover_reasons_) {
          if (reason == "Tastes bad") {
              suggested_strategies_to_reduce_leftovers_.push_back("Buy less food");
              suggested_strategies_to_reduce_leftovers_.push_back("Recycle leftovers");
          } 
          if (reason == "Too much leftovers") {
              suggested_strategies_to_reduce_leftovers_.push_back("Buy less food");
              suggested_strategies_to_reduce_leftovers_.push_back("Cook small servings");
              suggested_strategies_to_reduce_leftovers_.push_back("Recycle leftovers");
          } 
          if (reason == "Expired") {
            suggested_strategies_to_reduce_leftovers_.push_back("Donate before the expiration");
          } else {
              suggested_strategies_to_reduce_leftovers_.push_back("Recycle leftovers");
          }
      }
  }
  
    
    if (suggested_strategies_to_reduce_leftovers_.empty()) {
      suggested_strategies_to_reduce_leftovers_.push_back("Leftover waste is minimal. No action needed.");
    }
    
    
    
  }

  // Getters
  std::vector<std::string> MostCommonLeftover() const {
    return most_common_leftover_;
  }

  std::vector<std::string> MostCostlyLeftoverProducingMeals() const {
    return most_costly_leftover_producing_meals_;
  }

  double TotalCostOfLeftover() const {
    return total_cost_of_leftovers_;
  }

  std::vector<std::string> MostCommonLeftoverReasons() const {
    return most_common_leftover_reasons_;
  }

  std::vector<std::string> MostCommonDisposalMechanisms() const {
    return most_common_disposal_mechanisms_;
  }

  std::vector<std::string> SuggestLeftoverReductionStrategies() const {
    return suggested_strategies_to_reduce_leftovers_;
  }

 private:
  const std::vector<LeftoverRecord> &leftover_records_;
  std::vector<std::string> most_common_leftover_;
  std::vector<std::string> most_costly_leftover_producing_meals_;
  double total_cost_of_leftovers_;
  std::vector<std::string> most_common_leftover_reasons_;
  std::vector<std::string> most_common_disposal_mechanisms_;
  std::vector<std::string> suggested_strategies_to_reduce_leftovers_;
};

#endif  // LEFTOVER_REPORT_H_
