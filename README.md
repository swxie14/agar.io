# Agario
#### Caltech CS3 SP25 Game Design Document



## Section 0: Summary
Name: Agario \
Team: Zachary Pestrikov, Daniel Wareham, Samuel Xie \
Concept Statement: A two player game where various collections of planets compete to be the biggest. They devour each other and eat pellets around the map, and have abilities to help them do so. This game is based off of [Agar.io](agar.io).



## Section 1: Gameplay
### Fundamentals
In this space themed game, each player (either a user or bot) travels across the screen, controlling the direction of a collection of planets (circular bodies). The movements of all planets are dictated by forces. Pressing the WASD keys (or diagonal combinations such as W and D) creates thrusts to all of the player's planets in the same direction. Each planet always experiences a drag proportional to its velocity. The thrusts and drags are created such that larger planets have a slower terminal velocity than smaller planets.

When two planets of the same player overlap, they strongly repel each other with a repulsive force. When a planet collides with the wall, it experiences an even stronger repulsive force. Every other type of collision or overlap is allowed to happen and no repulsive forces are generated in those cases.


### Goal
The game is indefinite and the only goal is to maximize your score, which is the sum of the masses of its planets. Players start as one small planet and can move around on the screen. Whenever they get devoured, they get respawned as one small planet at a random place.


### Abilities
#### Eat
Circular pellets are initially spawned at random across the screen and continue to spawn randomly at a set rate. When a planet collides with a pellet, it eats the pellet. This adds to the mass of the planet, which also increases its radius because the radius of each planet changes based on its mass.

#### Devour
There are no repulsive forces when planets of different players collide or overlap. When the planet of a player significantly covers the planet of another player, that other player’s planet gets eaten by this player’s planet, and all of the mass is transferred. Tactically, devouring other players is the best way to increase your score by a large amount.

Additionally, viruses are stationary objects that are spawned randomly which, when devoured by a planet, split that planet into various smaller planets. Viruses can get larger if players eject pellets into them, allowing them to split bigger planets. Tactically, viruses should be avoided by all players with planets larger than them.

#### Split
A player can choose to split (the user does so by pressing the spacebar) at which point every planet gets divided into two planets of equal mass. One of each pair of the daughter planets gets shot out in the direction of movement at a certain initial velocity, but otherwise the new planets respond to controls and forces just like the old ones. Tactically, splitting can be done to gain distance on and devour a smaller player, or to increase one’s speed and eat at a faster rate.

After a certain amount of time, the planets of a player recombine back into fewer larger planets.

#### Eject
A player can choose to press a key to shoot a pellet out of each of their planets in the direction of movement. This uses up some of the mass of each planet. Tactically, this can be done to lure smaller opponents or to reduce mass and thus run away from a larger opponent at a faster speed.


### Bots
Dumb bots move randomly, changing direction every few seconds.\
Smart bots have the following features:
- Go in the direction of different objects (players/food/viruses/powerups)
- All abilities of the user


### User Interface
There is no graphical user interface to configure the settings of the game. Parameters are set by constants in the code and, once the game begins, the players only have the ability to control the game using the keyboard.

### Theme
The theme is simply skins for the backgrounds and sprites in the games. We will have a space theme which will have all players having space-based sprites (planets, black holes, moons, etc.), and a background that looks like space. All sprites will be circles.


### Controls
All game controls will be from the keyboard. The controls will be as follows (User 2 keys will do nothing if in singleplayer mode):
| Control       | User 1 key   | User 2 key |
| ------------- | ------------ | ---------- |
| Movement      |  WASD        | Arrow Keys |
| Split         |  Space       | Right Shift|
| Eject         |  E           | Enter      |
| Shoot         |  Q           | /          |
| Suck          |  R           | .          |



## Section 2: Feature Set
### Priority 1
Daniel: Player control (DONE), pellet generation (DONE) \
Samuel: Points, adjust planet radius with mass (DONE)  \
Zach:  Dumb bots (DONE)

### Priority 2
Daniel: Eat ability (DONE) Recombine ability \
Samuel: Viruses \
Zach: Devour ability (DONE)

### Priority 3
Daniel: Split ability \
Samuel: Eject ability \
Zach: Multiplayer: 2 players on same keyboard (WASD, arrows) (DONE)

### Priority 4
Daniel: smarter collision logic \
Samuel: Skins/Themes, leaderboard \
Zach:  Smart bots


## Section 3: Three week timeline
Week 1 (May 19) - Priority 1 & Priority 2 features \
Week 2 (May 26) - Priority 3 features \
Week 3 (June 2) - Priority 4 features



## Section 4: Disaster Recovery
### Daniel:
I will go to office hours and ask for the help of TAs. If needed, I will reduce my amount of sleep, socialising, or exercise in order to be able to increase the amount of time spent on this project.

### Zach:
I will go to office hours and ask for the help of TAs, specifically my idol and frankly favorite TA: Maximus Chen. I will also consider consulting the great Jedi of CS3. And will NOT HESITATE to speak directly with the ILLUSTRIOUS and FANTASTIC Professor Blank. Even if it requires me to LIVE IN ANNENBERG, I will do WHAT IS NECESSARY to FINISH THIS PROJECT!!!!!!

### Samuel:
This project is very meaningful to me and the shame I'll feel by letting down my groupmates will deeply sadden me and spiral me into a disaster state. This state will entail a necessary stop at the TA office where I will draft an outline of how I'll allocate a more significant portion of my schedule to completing my part of the project.



## Section 5: Possible further features
- Start menu, pause menu, high score + half of multiplayers
- Powerups
- Suck ability
- Shoot ability


### Graphical User Interface
At the start of the game, a start menu allows the user to, with the mouse, select single player or double player mode, and allows the user to select the number of dumb bots and smart bots. Additionally, the controls are shown, this session’s high scores are shown, various themes can be selected, and a start button can be pressed.

During the game, the game can be paused, which will display a menu that includes buttons to resume, restart, or end the game. Ending the game clears all bodies in the game, updates the high score if needed, and returns the user to the start menu.


### Powerups
A powerup is a circle, bigger than a pellet but smaller than the spawn size of planets, which, when eaten, gives the player a special ability.

#### Speed boost
For a few seconds, all planets of the player receive extra thrust.

#### Radius boost
For a few seconds, all planets of the player have their radius increased, allowing them to devour planets larger in mass than themselves.


#### Shoot
A player can choose to press a key to shoot a rectangular bullet out of each of their planets in the direction of movement. This uses up some of the mass of each planet. However, if these bullets hit a planet of another player while still travelling at a sufficient speed, it causes that planet to eject multiple pellets in all directions, the number of which depends on the bullet speed upon impact. If the bullet speed falls to below that threshold, it essentially becomes a pellet and can be eaten by anyone. Tactically, this can be used to attack opponents from a distance.

#### Suck
Once in a while, a player can choose to press a key to activate the suck ability for a short amount of time, which creates a gravitational attraction between each planet of the player and each planet of other players within a certain range for that duration of time. An indicator on screen shows whether the ability is available at any given time. Tactically, this ability can be used by larger players to help chase down and devour smaller players.