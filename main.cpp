#include <SFML/Graphics.hpp>

const sf::Keyboard::Key controls[4] = {
    sf::Keyboard::A,    // Player1 UP
    sf::Keyboard::Z,    // Player1 Down
    sf::Keyboard::Up,   // Player2 UP
    sf::Keyboard::Down  // Player2 Down
};

// Parameters
const sf::Vector2f paddleSize(25.f, 100.f);
const float ballRadius = 10.f;
const int gameWidth = 800;
const int gameHeight = 600;
const float paddleSpeed = 400.f;
const float paddleOffsetWall = 10.f;
const float time_step = 0.017f;

// Ball parameters
sf::Vector2f ball_velocity;
bool is_player_serving = true;
const float initial_velocity_x = 100.f;
const float initial_velocity_y = 60.f;
const float velocity_multiplier = 1.1f;

// Objects of the game
sf::CircleShape ball;
sf::RectangleShape paddles[2];

void reset() {
    // Reset paddle positions
    paddles[0].setPosition(
        paddleOffsetWall + paddleSize.x / 2.f,
        gameHeight / 2.f
    );

    paddles[1].setPosition(
        gameWidth - paddleOffsetWall - paddleSize.x / 2.f,
        gameHeight / 2.f
    );

    // Reset ball position
    ball.setPosition(gameWidth / 2.f, gameHeight / 2.f);

    // Reset ball velocity
    ball_velocity = {
        (is_player_serving ? initial_velocity_x : -initial_velocity_x),
        initial_velocity_y
    };
}

void init() {
    // Set size and origin of paddles
    for (sf::RectangleShape& p : paddles) {
        p.setSize(paddleSize);
        p.setOrigin(paddleSize / 2.f);
    }

    // Set size and origin of ball
    ball.setRadius(ballRadius);
    ball.setOrigin(ballRadius, ballRadius);

    reset();
}

void update(float dt) {
    // Handle paddle movement
    float direction = 0.0f;

    if (sf::Keyboard::isKeyPressed(controls[0])) {
        direction--;
    }

    if (sf::Keyboard::isKeyPressed(controls[1])) {
        direction++;
    }

    paddles[0].move(
        sf::Vector2f(0.f, direction * paddleSpeed * dt)
    );

    // Move the ball
    ball.move(ball_velocity * dt);

    // Check ball collision
    const float bx = ball.getPosition().x;
    const float by = ball.getPosition().y;

    if (by > gameHeight) {
        // Bottom wall
        ball_velocity.x *= velocity_multiplier;
        ball_velocity.y *= -velocity_multiplier;
        ball.move(sf::Vector2f(0.f, -10.f));

    }
    else if (by < 0) {
        // Top wall
        ball_velocity.x *= velocity_multiplier;
        ball_velocity.y *= -velocity_multiplier;
        ball.move(sf::Vector2f(0.f, 10.f));

    }
    else if (bx > gameWidth) {
        // Right wall
        reset();

    }
    else if (bx < 0) {
        // Left wall
        reset();
    }
}

void render(sf::RenderWindow& window) {
    // Draw everything
    window.draw(paddles[0]);
    window.draw(paddles[1]);
    window.draw(ball);
}

void clean() {
    // Free up memory if necessary
}

int main() {
    // Create the window
    sf::RenderWindow window(
        sf::VideoMode(gameWidth, gameHeight), "PONG"
    );

    window.setVerticalSyncEnabled(false);

    // Initialise game objects
    init();

    sf::Clock clock;

    while (window.isOpen()) {
        // Calculate delta time
        const float dt = clock.restart().asSeconds();

        // Handle window events
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        if (!window.isOpen()) {
            break;
        }

        // Update game logic
        update(dt);

        // Clear and render
        window.clear();
        render(window);

        // Display completed frame
        window.display();

        // Limit the framerate
        sf::Time elapsed = clock.getElapsedTime();

        if (elapsed < sf::seconds(time_step)) {
            sf::sleep(sf::seconds(time_step) - elapsed);
        }
    }

    clean();

    return 0;
}