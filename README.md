# Get Next Line — Resume du projet

**Resume**
Ce projet consiste a implementer une fonction `get_next_line` capable de lire un fichier (ou tout descripteur) ligne par ligne. La fonction doit conserver l'etat entre les appels, gerer la memoire proprement et renvoyer chaque ligne complete, y compris le caractere de fin de ligne lorsqu'il est present.

**Descripteur de fichier (fd)**
Un descripteur de fichier est un entier retourne par `open()` qui represente une ressource ouverte (fichier, stdin, socket, etc.). On le passe a `read()` pour lire les donnees. `get_next_line` utilise ce `fd` pour savoir d'ou lire et doit pouvoir gerer un ou plusieurs descripteurs selon la version bonus.

**Schema du descripteur de fichier**
![Linux File Descriptor Illustrated](assets/linux-file-descriptor-illustrated.png)
Ce schema montre le lien entre l'espace utilisateur et le noyau: chaque processus a sa table de descripteurs, un `fd` pointe vers une entree de la table des fichiers ouverts, puis vers un vnode/inode qui represente le fichier physique. C'est ce chemin que `read()` suit pour lire les donnees ligne par ligne.
Source: [ByteByteGo](https://blog.bytebytego.com/p/ep17-design-patterns-cheat-sheet)

**Exigences**
- Implementer `get_next_line(int fd)` en utilisant `read`.
- Retourner la ligne suivante a chaque appel, ou `NULL` en fin de fichier ou en cas d'erreur.
- Gérer un buffer de taille `BUFFER_SIZE` et conserver les restes entre appels.
- Eviter les fuites memoire et les acces invalides.
- Fournir une version bonus pour gerer plusieurs descripteurs en parallele (fichiers bonus inclus).

**Resultat attendu**
- Une fonction reutilisable pour lire des fichiers ou flux ligne par ligne.
- Un comportement stable sur de grands fichiers, de petits buffers, ou des lignes tres longues.
- Une base solide pour des outils qui analysent des fichiers ou des flux texte.

**Apprentissages**
- Gestion de la memoire dynamique et des buffers persistants.
- Lecture bas niveau avec `read` et gestion des cas limites (EOF, erreurs, lignes vides).
- Conception de fonctions robustes et testables.
- Organisation de code entre fichiers `.c` et `.h` et respect de contraintes de projet.
