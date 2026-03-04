# Breakout Replica Project

I have implemented a replica of the legendary **BREAKOUT** game. It was a true pleasure to work on such a cool project! 

## Game Overview & How to Play

### 1. Customization Menu
At the beginning, there is a menu where you can **customize the platform**. You can add different cubes to make it look exactly how you want. 
* **Constraints:** There is a limit on the number of cubes you can use.
* **Requirements:** I implemented specific restrictions regarding the platform's shape—it must be a **connected structure** in order to start the game.
![Customization Menu Interface](./README_img/Screenshot%202026-03-04%20203822.png)
### 2. Starting the Game
Once you are happy with your platform's design, you can hit the **Play button** located in the right corner.
* *Note:* The button must turn **green** before you can proceed.
* Press the **Spacebar** to launch the ball and begin the action.

### 3. Gameplay Mechanics
* **Controls:** Move the platform using the **Left and Right Arrow keys** on your keyboard.
* **Bricks:** The bricks have different resistance attributes, which are indicated by their **color**. A brick finally breaks after it turns **gray**.
* **Physics:** The collision physics were quite challenging to implement, but after a few days of work, I finally got it right and i also added a brick breaking animation and a camera shake :)

![Gameplay Action](./README_img/Screenshot%202026-03-04%20203846.png)
### 4. Lives and Winning/Losing
You start with **3 lives**. 
* **Game Over:** If you lose all your lives before breaking all the bricks, the game ends.
* **Victory:** You win once all the bricks on the map are destroyed.
* **Ending Screen:** In both cases, an ending screen will appear showing your **final score** and a **Replay button**.
![Restart Menu Interface](./README_img/Screenshot%202026-03-04%20205557.png)
