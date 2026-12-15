# Ft_nm

## Concepts:

### ELF binaries (Executable and Linkable Format)
Format standard de fichier binaire utilise sur la plupart des systemes de type Unix, notamment Linux  
Equivalent des fichiers .exe sous Windows
Un fichier ELF contient:
- du code machine brut
- regroupe des informations necessaires pour charger, lier et executer un programme

Une structure en 3 points:
- *L'en-tete ELF (ELF header)*: place au debut, il identifie le format et indique l'architecture du processeur, l'endianness et l'emplacement des autres tables.
- *Les segments (program headers)*: Destines au chargeur du system d'exploitation pour savoir quelles parties placer en memoire lors de l'execution.
- *les sections (section headers)*: Utilisees lors de la compilation, de l'edition den line ou de debogage.


### x86_32 binaries
Programme informatique deja compile, concu pour s'executer sur des processeurs utilisant l'architeture x86 en version 32 bits

Decomposition du terme:
- *Binary*: Fichier executable traduit en langage machine directement comprehensible par les processeur.
- *x86*: Famille d'architectures materielles developpee a l'origine par Intel.
- *32 bits*: Programme traite les donnees et afresse la memoire par blocs de 32 bits.

### x86_64 binaries
Programme informatique deja compile, concu pour s'executer sur des processeurs utilisant l'architeture x86 en version 64 bits


### object files
Fichier intermediaire genere par un compiateur ou un assembleur a partir de code source

### shared libraries (.so)
Fichier de code compile utilise principalement sur Linux et les systemes de type Unix pour etre partage par plusieur progremmes a l'execution



## Commandes:

### nm
Affiche les informations sur les symnoles dans les fichiers objet, les fichiers executables et les bibliotheques de fichiers objet.


### file
Determine le type de fichier

### readelf
Fonction qui offre un variete d'options pour explorer differents aspects d'un fichier ELF avec les options de la commande
- *-h*: Affiche le header ELF.
- *-S*: Affiche les sections du fichier.
- *-s*: Affiche les tables de symboles