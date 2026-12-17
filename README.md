# projet-snake
Un simple programme faisant tourner le jeu Snake sur le terminal.
N'A ETE TESTE QUE SUR WINDOWS /!\

## Structures :

Le snake est représenté par un vecteur de positions, dont le premier élément est la tête, et le reste est le corps. Les murs et les nourritures sont eux aussi stockés sous forme de vecteurs de positions. La nourriture est choisie aléatoirement parmi les cases libres, tout en évitant de spawn sur une case déjà utilisée. Cependant, certaines structures, telles que celle de la grille, se sont révélées peu pratiques par la suite.

## Fonctionnalités :

- Dans le menu, *Entrée* ouvre le choix du terrain, *Tab* ouvre la configuration des touches et *Echap* quitte le programme
- Possibilité de choisir la taille du terrain parmi 3 tailles prédéfinies
- *Tab* dans le menu permet d'assigner de nouvelles touches de déplacement
- Une nourriture en plus est ajoutée tous les cinq points
- La partie accélère tous les dix points : le délai entre les déplacements diminue de 20 ms à chaque palier, de 200 ms au départ jusqu'à un minimum de 50 ms

## Bilan : 

Le principal défi a été de faire fonctionner l'affichage graphique du jeu. Les tableaux apparaissaient à la suite et à l'envers, et le plateau clignotait. Cependant, c'était une erreur de taille de terminal, après l'avoir agrandie, plus de problème ! J'ai aussi eu un problème avec la manière dont j'ai fait les différentes structures utilisées : par exemple, je me suis rendu compte trop tard qu'une matrice aurait été parfaite pour l'affichage d'une grille, ce qui m'a forcé à faire beaucoup plus de fonctions à la place. Un autre problème encore a été l'affichage des touches directionnelles en tant que texte, qui rendait bizarre quand on affichait directement leur nom tel qu'il est utilisé par le terminal.
