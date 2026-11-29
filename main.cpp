#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

const sf::Keyboard::Key controls[4] = {
    sf::Keyboard::A,    // Player 1 UP
    sf::Keyboard::Z,    // Player 1 DOWN
    sf::Keyboard::Up,   // Player 2 UP
    sf::Keyboard::Down  // Player 2 DOWN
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

// Game objects
sf::CircleShape ball;
sf::RectangleShape paddles[2];

// Score variables
sf::Font font;
sf::Text text;
int player1Score = 0;
int player2Score = 0;

void reset() {
    // Reset paddle positions
    paddles[0].setPosition(
        paddleOffsetWall + paddleSize.x / 2.f,
        gameHeight / 2.f);

    paddles[1].setPosition(
        gameWidth - paddleOffsetWall - paddleSize.x / 2.f,
        gameHeight / 2.f);

    // Reset ball position and velocity
    ball.setPosition(gameWidth / 2.f, gameHeight / 2.f);

    ball_velocity = {
        is_player_serving ? initial_velocity_x : -initial_velocity_x,
        initial_velocity_y
    };

    // Update score text
    text.setString(std::to_string(player1Score) + " : " +
        std::to_string(player2Score));

    // Keep score centred
    text.setPosition(
        (gameWidth * .5f) - (text.getLocalBounds().width * .5f),
        0.f);
}

bool init() {
    // Set size and origin of paddles
    for (sf::RectangleShape& p : paddles) {
        p.setSize(paddleSize);
        p.setOrigin(paddleSize / 2.f);
    }

    // Set size and origin of ball
    ball.setRadius(ballRadius);
    ball.setOrigin(ballRadius, ballRadius);

    // Load font
    if (!font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        return false;
    }

    text.setFont(font);
    text.setCharacterSize(24);

    reset();
    return true;
}

void update(float dt) {
    // Player 1 movement
    float direction = 0.f;

    if (sf::Keyboard::isKeyPressed(controls[0]))
        direction--;

    if (sf::Keyboard::isKeyPressed(controls[1]))
        direction++;

    paddles[0].move(0.f, direction * paddleSpeed * dt);

    // Player 2 movement
    direction = 0.f;

    if (sf::Keyboard::isKeyPressed(controls[2]))
        direction--;

    if (sf::Keyboard::isKeyPressed(controls[3]))
        direction++;

    paddles[1].move(0.f, direction * paddleSpeed * dt);

    // Keep paddles inside the window
    for (sf::RectangleShape& p : paddles) {
        if (p.getPosition().y < paddleSize.y / 2.f)
            p.setPosition(p.getPosition().x, paddleSize.y / 2.f);

        if (p.getPosition().y > gameHeight - paddleSize.y / 2.f)
            p.setPosition(p.getPosition().x,
                gameHeight - paddleSize.y / 2.f);
    }

    // Move ball
    ball.move(ball_velocity * dt);

    const float bx = ball.getPosition().x;
    const float by = ball.getPosition().y;

    // Bottom wall collision
    if (by > gameHeight - ballRadius) {
        ball_velocity.x *= velocity_multiplier;
        ball_velocity.y *= -velocity_multiplier;
        ball.setPosition(bx, gameHeight - ballRadius);
    }

    // Top wall collision
    else if (by < ballRadius) {
        ball_velocity.x *= velocity_multiplier;
        ball_velocity.y *= -velocity_multiplier;
        ball.setPosition(bx, ballRadius);
    }

    // Left paddle collision
    if (ball_velocity.x < 0 &&
        ball.getGlobalBounds().intersects(paddles[0].getGlobalBounds())) {
        ball_velocity.x *= -velocity_multiplier;
        ball_velocity.y *= velocity_multiplier;

        ball.setPosition(
            paddles[0].getPosition().x + paddleSize.x / 2.f + ballRadius,
            ball.getPosition().y);
    }

    // Right paddle collision
    else if (ball_velocity.x > 0 &&
        ball.getGlobalBounds().intersects(paddles[1].getGlobalBounds())) {
        ball_velocity.x *= -velocity_multiplier;
        ball_velocity.y *= velocity_multiplier;

        ball.setPosition(
            paddles[1].getPosition().x - paddleSize.x / 2.f - ballRadius,
            ball.getPosition().y);
    }

    // Right scoring wall
    if (ball.getPosition().x > gameWidth) {
        player1Score++;
        is_player_serving = false;
        reset();
    }

    // Left scoring wall
    else if (ball.getPosition().x < 0) {
        player2Score++;
        is_player_serving = true;
        reset();
    }
}

void render(sf::RenderWindow& window) {
    window.draw(paddles[0]);
    window.draw(paddles[1]);
    window.draw(ball);
    window.draw(text);
}

void clean() {
    // No manually allocated memory to free
}

int main() {
    sf::RenderWindow window(
        sf::VideoMode(gameWidth, gameHeight), "PONG");

    window.setVerticalSyncEnabled(false);

    if (!init())
        return 1;

    sf::Clock clock;

    while (window.isOpen()) {
        const float dt = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
            window.close();

        if (!window.isOpen())
            break;

        update(dt);

        window.clear();
        render(window);
        window.display();

        sf::Time elapsed = clock.getElapsedTime();

        if (elapsed < sf::seconds(time_step))
            sf::sleep(sf::seconds(time_step) - elapsed);
    }

    clean();
    return 0;
}