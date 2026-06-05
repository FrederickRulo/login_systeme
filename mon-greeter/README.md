# mon-greeter

Un greeter LightDM minimaliste écrit en **Qt5 / C++**, conçu pour remplacer l'écran de connexion par défaut sur Linux. Il affiche une horloge en temps réel, permet de choisir la session de bureau, et s'authentifie via l'API LightDM native.

---

## Aperçu

- Affichage de l'heure et de la date en français (format `HH:mm` / `dddd dd MMMM yyyy`)
- Champ nom d'utilisateur + mot de passe
- Liste déroulante des sessions disponibles (GNOME, KDE, XFCE…)
- Authentification via `liblightdm-qt5`
- Fenêtre plein écran non-fermable (touches Échap et fermeture bloquées)
- Messages d'erreur / succès en couleur

---

## Prérequis

### Système

| Dépendance | Paquet (Debian/Ubuntu) |
|---|---|
| Qt 5 (Core, Gui, Widgets) | `qtbase5-dev` |
| LightDM Qt5 | `liblightdm-qt5-3-dev` |
| qmake | `qt5-qmake` ou `qtchooser` |
| g++ / make | `build-essential` |

```bash
sudo apt install build-essential qtbase5-dev qt5-qmake liblightdm-qt5-3-dev
```

> **Arch Linux / Manjaro**
> ```bash
> sudo pacman -S qt5-base lightdm-qt-greeter
> ```

---

## Compilation

```bash
# 1. Cloner le dépôt
git clone https://github.com/<votre-pseudo>/mon-greeter.git
cd mon-greeter

# 2. Générer le Makefile
qmake interface.pro

# 3. Compiler
make -j$(nproc)
```

Le binaire `interface` est produit dans le répertoire courant.

---

## Installation en tant que greeter LightDM

### 1. Copier le binaire

```bash
sudo cp interface /usr/share/lightdm-greeter/mon-greeter
sudo chmod +x /usr/share/lightdm-greeter/mon-greeter
```

### 2. Créer le fichier `.desktop`

```bash
sudo tee /usr/share/xgreeters/mon-greeter.desktop > /dev/null <<EOF
[Desktop Entry]
Name=mon-greeter
Comment=Greeter Qt5 personnalisé
Exec=/usr/share/lightdm-greeter/mon-greeter
Type=Application
EOF
```

### 3. Configurer LightDM

Éditez `/etc/lightdm/lightdm.conf` :

```ini
[Seat:*]
greeter-session=mon-greeter
```

### 4. Redémarrer LightDM

```bash
sudo systemctl restart lightdm
```

> ⚠️ **Attention** : testez d'abord dans une session TTY ou via `lightdm --test-mode` avant de redémarrer le service, pour éviter de vous retrouver bloqué sans écran de connexion fonctionnel.

---

## Test hors LightDM (mode développement)

LightDM doit être lancé pour que `connectSync()` fonctionne. Pour tester l'interface graphique uniquement sans LightDM :

```bash
lightdm --test-mode --debug &
./interface
```

Ou compilez temporairement avec `LIBS` vide dans le `.pro` et simulez l'authentification avec un flag de compilation.

---

## Structure du projet

```
mon-greeter/
├── interface.pro       # Fichier de projet Qt (qmake)
├── main.cpp            # Point d'entrée, plein écran
├── mainwindow.h        # Déclaration de la fenêtre principale
├── mainwindow.cpp      # Logique UI + intégration LightDM
└── mainwindow.ui       # Interface graphique (Qt Designer)
```

---

## Dépendances Qt utilisées

```
QT += core gui widgets
LIBS += -llightdm-qt5-3
INCLUDEPATH += /usr/include/lightdm-qt5-3
CONFIG += c++11
```

---

## Contribuer

Les contributions sont les bienvenues ! Pour signaler un bug ou proposer une amélioration :

1. Forkez le dépôt
2. Créez une branche : `git checkout -b feature/ma-feature`
3. Committez vos changements : `git commit -m "feat: description"`
4. Poussez : `git push origin feature/ma-feature`
5. Ouvrez une Pull Request

---

## Licence

Ce projet est distribué sous licence **MIT**. Voir le fichier [LICENSE](LICENSE) pour plus de détails.
