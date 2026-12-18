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


## Fonctions:

### fstat
``` bash
int fstat(int fd, struct stat *)
```
Rempli une structure stat avec ses métadonnées.
on utilise:
-  *st.st_size*: taille en octet
- *st.st_mode*: type du fichier (régulier, dossier ...)
``` bash
S_ISREG(st.st_mode); # pour refuser les dossiers
```

### mmap
```bash
mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATIVE, fd, 0);
# NULL          -> le system choisi l'adresse
# st.st_size    -> combien d'octer pour projeter
# PROT_READ     -> lecture seule
# MAP_PRIVATIVE -> modification privée (le fichier n'est jamais modifié)
# fd            -> quel fichier
# 0             -> a partir de l'octet 0
```
mmap met le fichier en mémoire
il fait apparaitre le contenu du fichier dans la mémoire de mon programme. On obtient un pointeur qui nous permet de lire comme un tableau les données.


### Les structures de <elf.h>

| Structure | Représente | Préfixe des champs |
|---|---|---|
| `Elf64_Ehdr` | En-tête du fichier (début, 64 octets) | `e_` |
| `Elf64_Shdr` | Une entrée de la table des sections | `sh_` |
| `Elf64_Sym` | Un symbole | `st_` |

(Même chose en 32 bits avec `Elf32_...`.)

### Les champs de l'en-tête utiles pour nm

| Champ | Signification | Ligne de `readelf -h` |
|---|---|---|
| `e_ident[EI_CLASS]` | 1 = 32 bits, 2 = 64 bits | Class |
| `e_shoff` | Octet où commence la table des sections | Start of section headers |
| `e_shnum` | Nombre de sections | Number of section headers |
| `e_shentsize` | Taille d'une entrée de la table | Size of section headers |

### Suivre les offsets

Le header ne contient pas les symboles, seulement des adresses (offsets,
en octets depuis le début du fichier) vers la suite :

```
Header ── e_shoff ──► table des sections ── sh_offset ──► contenu d'une section
```
