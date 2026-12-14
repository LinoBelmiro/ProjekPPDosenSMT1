// Giovanni valerian
void resetBall() {
    ballX = paddleX + (paddleWidth / 2);
    ballY = paddleY - 1;
    ballDirX = 0;  // Mulai lurus ke atas agar mudah dikontrol
    ballDirY = -1;
}

void drawBall() {
    attron(COLOR_PAIR(3) | A_BOLD);
    mvaddch(ballY, ballX, 'O');
    attroff(COLOR_PAIR(3) | A_BOLD);
}

void updateBall() {
    ballX += ballDirX;
    ballY += ballDirY;

    // Pantulan dinding kiri & kanan
    if (ballX <= 1) {
        ballX = 1;
        ballDirX = -ballDirX;
    } else if (ballX >= WIDTH - 1) {
        ballX = WIDTH - 1;
        ballDirX = -ballDirX;
    }

    // Pantulan dinding atas
    if (ballY <= 1) {
        ballY = 1;
        ballDirY = -ballDirY;
    }

    // Pantulan saat mengenai Paddle (3 zona: kiri, tengah lurus, kanan)
    if (ballY == paddleY - 1 && ballX >= paddleX && ballX < paddleX + paddleWidth) {
        ballDirY = -1;
        int hitOffset = ballX - paddleX;
        int sideZone = paddleWidth / 3;

        if (hitOffset < sideZone) {
            ballDirX = -1; // Pantul serong kiri
        } else if (hitOffset >= paddleWidth - sideZone) {
            ballDirX = 1;  // Pantul serong kanan
        } else {
            ballDirX = 0;  // Pantul lurus ke atas
        }
    }

    // Bola jatuh melewati batas bawah (nyawa berkurang)
    if (ballY >= HEIGHT - 1) {
        lives--;
        if (lives > 0) {
            resetBall();
        } else {
            isRunning = false;
        }
    }
}