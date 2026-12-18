# PARINVADERS

A simple linear Shoot em up game about paris getting invaded but the boss shows it was already under control.

## Folder Level managment

```text
You can add more level.txt in the level folder up to 9 (haven't tested after 9)
Following this architecture : Level1.txt Level2.txt
Where you add 1 to the previous level.txt to increase the game lenght
```

## Level managment 
Exemple of a level file
```text
TITRE 1-Parinvaders
VITESSE 200
FIN 3400

# ENNEMI type(0=Basique, 1=Rapide, 2=Tank) distance hauteur_0_a_7
ENNEMI 0 1000 1
ENNEMI 1 1000 3
ENNEMI 0 1000 5
ENNEMI 1 1000 7
ENNEMI 2 1000 6

ENNEMI 2 1200 3
ENNEMI 2 1200 6

ENNEMI 1 1400 1
ENNEMI 1 1400 4
ENNEMI 2 1600 2
ENNEMI 0 1750 1
ENNEMI 0 1750 5

ENNEMI 2 2000 1
ENNEMI 1 2100 3
ENNEMI 0 2200 2
ENNEMI 2 2200 5
ENNEMI 1 2400 4
```
TITRE 1-Parinvaders (Here you can put a level name)

VITESSE 200 (here you can put the speed at which the background goes)

FIN 3400 (and here you cnan put the finish line of the level)

---

For the ENNEMI (yes we speak verrry goood frenghlish)
here are the values you can tweak and what they do

type(0=Basique, 1=Rapide, 2=Tank) / distance /  hauteur de 0 a 7
