# 2627_ESE_SOC_FPGA_TAILLEPIERRE_TAOUIS

**TP1 : Mise en place du système (DE10-Nano)**

**Q4. Que fait wget ?**

wget est un utilitaire en ligne de commande qui télécharge des fichiers depuis le réseau (il supporte les protocoles HTTP, HTTPS et FTP). Il fonctionne sans interface graphique et de manière non interactive, ce qui le rend utilisable dans des scripts. Il peut aussi reprendre un téléchargement interrompu (-c).

Ici, il sert à récupérer l'archive .tar.xz de la toolchain GCC pour ARM depuis le site d'Arm.

**Q5. Que signifient les paramètres -xvf passés à tar ?**

|Option |	Signification                                                           |
|-------|-------------------------------------------------------------------------|
|x      |	extract : extraire le contenu de l'archive                              |
|v	    | verbose : afficher les fichiers au fur et à mesure de l'extraction      |
|f	    | file : indique que l'archive à traiter est le fichier donné juste après |

Le format de compression (.xz) est détecté automatiquement par tar.

**Q6. Quel type d'objet est CROSS_COMPILE ? Pourquoi est-ce que la ligne finit par un tiret - ?**

CROSS_COMPILE est une variable d'environnement (de type chaîne de caractères), définie avec export pour qu'elle soit transmise aux programmes lancés depuis le terminal, notamment make. C'est pour cette raison qu'il faut la redéfinir dans chaque nouveau terminal.

Elle contient un préfixe et non le chemin d'un exécutable. Les Makefiles de U-Boot et du noyau construisent le nom des outils en collant ce préfixe devant le nom de l'outil. Le tiret final fait partie du nom des outils de la toolchain. Sans lui, on obtiendrait ...gnueabihfgcc, qui n'existe pas.

**Bootloader (U-Boot)**

**Définir une adresse MAC**

On fixe une adresse MAC. Sans ça, on aurait une adresse MAC aléatoire à chaque démarrage.

**Q1. Quels seraient les risques ?**

Le serveur DHCP associe l'adresse IP à l'adresse MAC. Une MAC différente à chaque démarrage donne donc une IP différente, ce qui rend la carte difficile à retrouver (SSH, etc.) et empêche de lui réserver une IP fixe. Les règles basées sur la MAC (filtrage, réservation DHCP) ne fonctionnent plus non plus. Il existe également un risque, très faible, qu'une MAC générée au hasard soit identique à celle d'un autre équipement du réseau, ce qui provoquerait un conflit et des coupures de connexion.

**Q2 (compilation). Que signifie -j 8 ?**

L'option -j N indique à make de lancer N tâches de compilation en parallèle. Avec -j 8, 8 fichiers sont compilés simultanément, ce qui accélère nettement la compilation sur une machine multi-cœurs.

**Root File System Debian**

**Q2 Qu'est-ce que Debian ? Qu'est-ce que trixie ?**

Debian est une distribution GNU/Linux libre, développée par une communauté de bénévoles (Debian Project). Elle est connue pour sa stabilité et son très grand nombre de paquets, installés avec apt et dpkg. Elle est la base de nombreuses autres distributions (Ubuntu, Raspberry Pi OS, etc).
trixie est le nom de code de Debian 13. Chaque version de Debian porte le nom d'un personnage de Toy Story. Ici, trixie indique à debootstrap quelle version installer.

**Second stage**

**Q2 (chroot). Quel est le rôle de la commande chroot ?**

chroot (change root) change le répertoire racine / vu par un processus et ses enfants. Dans ce TP, après chroot rootfs /bin/bash, le dossier rootfs/ devient le / du shell : on travaille donc comme si on était dans le système ARM Debian en cours de construction (installation de paquets, mot de passe, configuration) sans quitter le PC.

Comme le rootfs contient des binaires ARM et que le PC est x86_64, on copie qemu-arm-static dans le rootfs : cet émulateur exécute les binaires ARM sur le processeur du PC. On le supprime à la fin (étape de nettoyage).

**Q3 (debootstrap). Que fait la commande debootstrap ?**
debootstrap installe un système Debian minimal dans un répertoire en téléchargeant les paquets nécessaires depuis un miroir Debian. Il fonctionne en deux temps :

First stage (--foreign) : téléchargement et extraction des paquets .deb dans rootfs/. Cette étape n'exécute aucun programme ARM, ce qui est nécessaire car l'architecture cible (armhf) est différente de celle du PC.
Second stage (/debootstrap/debootstrap --second-stage) : lancé dans le chroot (via QEMU), il installe et configure réellement les paquets, notamment en exécutant leurs scripts de configuration.

**Quel est le rôle du fichier fstab ?**
/etc/fstab (file systems table) liste les systèmes de fichiers à monter automatiquement au démarrage. Chaque ligne contient six champs : périphérique, point de montage, type, options, dump, pass (ordre de vérification au démarrage).

Les deux lignes ajoutées signifient :

none		    /tmp	tmpfs	defaults,noatime,mode=1777	0	0

/dev/mmcblk0p2	/	    ext4	defaults	                0	1

- /tmp est monté en tmpfs (en RAM), accessible en écriture à tous (mode=1777). Cela évite d'écrire inutilement sur la carte SD.
- La racine / est la deuxième partition de la carte SD (/dev/mmcblk0p2), au format ext4. Le 1 final indique qu'elle est vérifiée en premier au démarrage.

**Q Qu'est-ce qu'une locale ?**

Une locale est un ensemble de paramètres régionaux utilisés par le système et les programmes : langue des messages, jeu de caractères (encodage), format des dates et des heures, séparateurs décimaux, monnaie, ordre de tri alphabétique, etc. en_US.UTF-8 signifie anglais américain avec l'encodage UTF-8. Sans locale correctement générée, certains programmes affichent des avertissements ou gèrent mal les caractères accentués.

- Résumé de la configuration effectuée dans le chroot
- Installation de vim, du serveur SSH (openssh-server), de haveged, net-tools, build-essential et device-tree-compiler.
- Nom de machine défini dans /etc/hostname (de10-<initiales>).
- Mot de passe root défini avec passwd.
- /etc/fstab configuré.
- Console série activée avec systemctl enable serial-getty@ttyS0.service.
- Locale en_US.UTF-8 générée.
- Réseau configuré dans /etc/network/interfaces (DHCP sur end0).
- PermitRootLogin yes ajouté dans /etc/ssh/sshd_config.
- Nettoyage (apt clean, suppression de qemu-arm-static), puis création de l'archive rootfs.tar.bz2.

**Partitionner l'image**

**Q1 Qu'est-ce qu'une partition ?**

Une partition est une portion contiguë d'un support de stockage (disque, carte SD) traitée comme un espace indépendant. Chaque partition peut avoir son propre système de fichiers (FAT32, ext4, etc.) ou contenir des données brutes. Les partitions et leur emplacement sont décrits dans une table de partitions (ici de type DOS/MBR) stockée au début du support.

**Q (image). Qu'est-ce qu'une image ?**

Une image disque est un fichier qui contient une copie bit à bit du contenu d'un support de stockage : table de partitions, partitions, systèmes de fichiers et données. Ici, sdcard.img est un fichier de 2 Go qui reproduit exactement ce que contiendra la carte SD.
