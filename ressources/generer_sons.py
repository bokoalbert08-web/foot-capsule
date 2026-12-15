# Genere les 6 sons legers de Foot Mboa au format WAV PCM 16 bits mono (22050 Hz) :
#   - ressources/musique.wav        : boucle musicale legere (8,0 s, 120 BPM)
#   - ressources/choc_capsules.wav  : choc metallique capsule contre capsule
#   - ressources/choc_ballon.wav    : frappe souple capsule contre ballon
#   - ressources/choc_bord.wav      : rebond mat sur le bord du terrain
#   - ressources/but.wav            : sifflet court et accord de celebration
#   - ressources/interface.wav      : clic discret d'interface
# Synthetises par code avec la bibliotheque standard Python, sans fichier externe
# ni licence tierce (graine fixe -> sortie reproductible).
# Usage : python3 generer_sons.py (depuis ressources/)

import math
import os
import random
import struct
import wave

SR = 22050  # frequence d'echantillonnage legere, compatible NKAudio WAV PCM 16 bits


def ecrire_wav(nom, echantillons):
    dossier = os.path.dirname(os.path.abspath(__file__))
    chemin = os.path.join(dossier, nom)
    donnees = bytearray()
    for x in echantillons:
        if x > 1.0:
            x = 1.0
        elif x < -1.0:
            x = -1.0
        donnees.extend(struct.pack("<h", int(round(x * 32767.0))))
    with wave.open(chemin, "wb") as wf:
        wf.setnchannels(1)
        wf.setsampwidth(2)
        wf.setframerate(SR)
        wf.writeframes(bytes(donnees))
    taille = os.path.getsize(chemin)
    duree = len(echantillons) / float(SR)
    print(f"{nom:20s} : {duree:.2f} s, {taille} octets")


def generer_choc_capsules():
    # Claquement sec metallique de deux capsules : transitoire bref + 3 modes aigus.
    rng = random.Random(101)
    n = int(SR * 0.10)
    out = []
    for i in range(n):
        t = i / float(SR)
        attaque = min(1.0, t / 0.0015)
        bruit = (rng.uniform(-1.0, 1.0)) * math.exp(-t * 260.0) * 0.35
        metal = (
            0.45 * math.sin(2.0 * math.pi * 1850.0 * t) * math.exp(-t * 48.0)
            + 0.32 * math.sin(2.0 * math.pi * 2920.0 * t) * math.exp(-t * 62.0)
            + 0.20 * math.sin(2.0 * math.pi * 4480.0 * t) * math.exp(-t * 85.0)
        )
        out.append(0.82 * attaque * (bruit + metal))
    return out


def generer_choc_ballon():
    # Frappe souple et elastique : glissement de frequence 260 -> 95 Hz + impact doux.
    rng = random.Random(202)
    n = int(SR * 0.13)
    out = []
    phase = 0.0
    for i in range(n):
        t = i / float(SR)
        attaque = min(1.0, t / 0.002)
        freq = 95.0 + 165.0 * math.exp(-t * 36.0)
        phase += 2.0 * math.pi * freq / float(SR)
        corps = math.sin(phase) * math.exp(-t * 26.0) * 0.78
        claque = rng.uniform(-1.0, 1.0) * math.exp(-t * 170.0) * 0.22
        out.append(0.85 * attaque * (corps + claque))
    return out


def generer_choc_bord():
    # Rebond mat sur bordure bois/caoutchouc : deux resonances graves-mediums.
    rng = random.Random(303)
    n = int(SR * 0.11)
    out = []
    for i in range(n):
        t = i / float(SR)
        attaque = min(1.0, t / 0.0018)
        bois = (
            0.58 * math.sin(2.0 * math.pi * 185.0 * t) * math.exp(-t * 34.0)
            + 0.30 * math.sin(2.0 * math.pi * 335.0 * t) * math.exp(-t * 52.0)
        )
        impact = rng.uniform(-1.0, 1.0) * math.exp(-t * 220.0) * 0.18
        out.append(0.82 * attaque * (bois + impact))
    return out


def generer_but():
    # Bref coup de sifflet d'arbitre (0..0,24 s) suivi d'un arpege majeur joyeux (0,18..0,85 s).
    n = int(SR * 0.85)
    out = [0.0] * n

    # 1. Sifflet module en amplitude (trille a 34 Hz autour de 2620 Hz)
    for i in range(int(SR * 0.26)):
        t = i / float(SR)
        env = min(1.0, t / 0.012) * math.exp(-max(0.0, t - 0.14) * 28.0)
        trille = 0.72 + 0.28 * math.sin(2.0 * math.pi * 34.0 * t)
        s = math.sin(2.0 * math.pi * 2620.0 * t) + 0.15 * math.sin(2.0 * math.pi * 5240.0 * t)
        out[i] += 0.34 * env * trille * s

    # 2. Fanfare courte en Do majeur (C5, E5, G5, C6)
    notes = [
        (0.18, 523.25, 0.35),
        (0.27, 659.25, 0.35),
        (0.36, 783.99, 0.42),
        (0.45, 1046.50, 0.40),
    ]
    for debut, freq, duree in notes:
        i0 = int(debut * SR)
        i1 = min(n, int((debut + duree) * SR))
        for i in range(i0, i1):
            t = (i - i0) / float(SR)
            env = min(1.0, t / 0.01) * math.exp(-t * 6.0)
            onde = (
                0.70 * math.sin(2.0 * math.pi * freq * t)
                + 0.22 * math.sin(2.0 * math.pi * 2.0 * freq * t)
                + 0.08 * math.sin(2.0 * math.pi * 3.0 * freq * t)
            )
            out[i] += 0.36 * env * onde

    # Fondu de sortie doux sur les 20 dernieres ms
    fondu = int(SR * 0.02)
    for k in range(fondu):
        out[n - 1 - k] *= k / float(fondu)
    return out


def generer_interface():
    # Clic d'interface discret et net : petite montee 880 -> 1320 Hz sur 55 ms.
    n = int(SR * 0.055)
    out = []
    phase = 0.0
    for i in range(n):
        t = i / float(SR)
        u = i / float(n - 1)
        env = math.sin(math.pi * u) * math.exp(-t * 28.0)
        freq = 880.0 + 440.0 * u
        phase += 2.0 * math.pi * freq / float(SR)
        out.append(0.55 * env * math.sin(phase))
    return out


def generer_musique():
    # Boucle musicale legere de 8,0 s (4 mesures a 120 BPM, 32 croches de 0,25 s).
    # Progression chaleureuse pentatonique / kalimba (Do - Sol - La m - Fa) + pulsation douce.
    rng = random.Random(606)
    duree = 8.0
    n = int(SR * duree)
    out = [0.0] * n
    pas = 0.25  # 1 croche a 120 BPM

    # Frequences (Hz)
    NOTES = {
        "C3": 130.81, "F3": 174.61, "G3": 196.00, "A3": 220.00,
        "C4": 261.63, "D4": 293.66, "E4": 329.63, "G4": 392.00, "A4": 440.00,
        "C5": 523.25, "D5": 587.33, "E5": 659.25,
    }

    basse_mesures = ["C3", "G3", "A3", "F3"]
    melodie = [
        # Mesure 1 (Do)
        "E4", "G4", "C5", None, "G4", "E4", "D4", None,
        # Mesure 2 (Sol)
        "D4", "G4", "D5", None, "G4", "E4", "D4", None,
        # Mesure 3 (La m)
        "E4", "A4", "C5", None, "A4", "G4", "E4", None,
        # Mesure 4 (Fa -> retour Do)
        "C4", "E4", "G4", "A4", "G4", "E4", "D4", None,
    ]

    # Basse ronde sur les temps 1 et 3 de chaque mesure
    for m, note_nom in enumerate(basse_mesures):
        freq = NOTES[note_nom]
        for temps in (0.0, 1.0):
            debut = m * 2.0 + temps
            i0 = int(debut * SR)
            lon = int(0.85 * SR)
            for k in range(lon):
                idx = (i0 + k) % n
                t = k / float(SR)
                env = min(1.0, t / 0.015) * math.exp(-t * 3.8)
                out[idx] += 0.16 * env * (
                    math.sin(2.0 * math.pi * freq * t)
                    + 0.25 * math.sin(2.0 * math.pi * 2.0 * freq * t)
                )

    # Melodie type kalimba (attaque douce, harmonique 2 legere)
    for step, note_nom in enumerate(melodie):
        if note_nom is None:
            continue
        freq = NOTES[note_nom]
        i0 = int(step * pas * SR)
        lon = int(0.45 * SR)
        for k in range(lon):
            idx = (i0 + k) % n
            t = k / float(SR)
            env = min(1.0, t / 0.006) * math.exp(-t * 7.5)
            out[idx] += 0.17 * env * (
                0.80 * math.sin(2.0 * math.pi * freq * t)
                + 0.20 * math.sin(2.0 * math.pi * 2.0 * freq * t)
            )

    # Pulsation percussive discrete (grosse caisse douce sur les temps + shaker sur contretemps)
    for step in range(32):
        i0 = int(step * pas * SR)
        if step % 2 == 0:
            # Temps : petit coup grave doux
            phase = 0.0
            for k in range(int(0.09 * SR)):
                idx = (i0 + k) % n
                t = k / float(SR)
                freq = 58.0 + 75.0 * math.exp(-t * 42.0)
                phase += 2.0 * math.pi * freq / float(SR)
                out[idx] += 0.13 * math.sin(phase) * math.exp(-t * 30.0)
        else:
            # Contretemps : shaker leger
            for k in range(int(0.04 * SR)):
                idx = (i0 + k) % n
                t = k / float(SR)
                out[idx] += 0.035 * rng.uniform(-1.0, 1.0) * math.exp(-t * 85.0)

    # Micro-fondu aux bords (5 ms) pour boucle sans clic
    fondu = int(SR * 0.005)
    for k in range(fondu):
        w = k / float(fondu)
        out[k] *= w
        out[n - 1 - k] *= w
    return out


def main():
    ecrire_wav("choc_capsules.wav", generer_choc_capsules())
    ecrire_wav("choc_ballon.wav", generer_choc_ballon())
    ecrire_wav("choc_bord.wav", generer_choc_bord())
    ecrire_wav("but.wav", generer_but())
    ecrire_wav("interface.wav", generer_interface())
    ecrire_wav("musique.wav", generer_musique())


if __name__ == "__main__":
    main()
