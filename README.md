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
