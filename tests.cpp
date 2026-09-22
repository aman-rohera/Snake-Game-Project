#define main game_main
#include "Final_Game.cpp"
#undef main

#include <iostream>
#include <cassert>
#include <cstdlib>

// Test double deriving from Game, utilizing the Object Seam
class TestableGame : public Game {
public:
    void spawnFood() override {
        // Prevent random food placement; place food at fixed coordinate
        food = {10, 10};
    }
    
    // Expose update method for deterministic testing
    void stepUpdate() {
        update();
    }
};

void test_rule_1_snake_movement() {
    Snake s;
    pair<int,int> initialHead = s.getHead(); // (10, 10)
    size_t initialLength = s.getBody().size(); // 3
    
    s.move(false); // Move RIGHT
    
    pair<int,int> newHead = s.getHead();
    assert(newHead.first == initialHead.first);
    assert(newHead.second == initialHead.second + 1); // Column incremented by 1
    assert(s.getBody().size() == initialLength); // Length unchanged
    std::cout << "[PASS] Rule 1: Snake movement advances head rightward by 1 column.\n";
}

void test_rule_2_reversing_direction_ignored() {
    Snake s;
    pair<int,int> initialHead = s.getHead(); // (10, 10)
    
    s.setDirection(LEFT); // Attempt 180-degree reversal while moving RIGHT
    s.move(false); // Should still move RIGHT
    
    pair<int,int> newHead = s.getHead();
    assert(newHead.first == initialHead.first);
    assert(newHead.second == initialHead.second + 1); // Still moved RIGHT, not LEFT
    std::cout << "[PASS] Rule 2: Reversing direction 180 degrees (RIGHT -> LEFT) is ignored.\n";
}

void test_rule_4_score_increment_on_eating_food() {
    TestableGame game;
    // Initial score is 0
    assert(game.getScore() == 0);
    
    // Position food directly at current snake head (10, 10) so grow evaluates to true during update tick
    game.setFood({10, 10});
    
    game.stepUpdate(); // Executes one game update tick
    
    // Score should increase from 0 to 1
    assert(game.getScore() == 1);
    std::cout << "[PASS] Rule 4: Eating food increments player score by 1.\n";
}

int main() {
    std::cout << "========================================\n";
    std::cout << "Running Lab 4 Unit Tests (with Seam)...\n";
    std::cout << "========================================\n";
    
    test_rule_1_snake_movement();
    test_rule_2_reversing_direction_ignored();
    test_rule_4_score_increment_on_eating_food();
    
    std::cout << "========================================\n";
    std::cout << "All Lab 4 tests passed successfully!\n";
    std::cout << "========================================\n";
    return 0;
}
