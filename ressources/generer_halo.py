# Génère ressources/halo.png : une planche de 8 images (96 x 96 pixels chacune,
# côte à côte) d'un anneau jaune qui grandit et s'efface. Dessinée par code,
# sans image extérieure. Usage : python generer_halo.py
from PIL import Image, ImageDraw

N = 8            # nombre d'images de l'animation
T = 96           # taille d'une image en pixels
S = 4            # sur-échantillonnage, pour des bords lisses

planche = Image.new("RGBA", (N * T, T), (0, 0, 0, 0))
for i in range(N):
    t = i / (N - 1)                       # 0 -> 1 au fil de l'animation
    grande = Image.new("RGBA", (T * S, T * S), (0, 0, 0, 0))
    d = ImageDraw.Draw(grande)
    cx = cy = T * S / 2
    rayon = (0.34 + 0.14 * t) * T * S     # l'anneau grandit
    epaisseur = (0.07 - 0.03 * t) * T * S # et s'affine
    alpha = int(255 * (1.0 - t * 0.85))   # et s'efface
    d.ellipse((cx - rayon, cy - rayon, cx + rayon, cy + rayon),
              outline=(255, 220, 80, alpha), width=max(1, int(epaisseur)))
    planche.paste(grande.resize((T, T), Image.LANCZOS), (i * T, 0))

planche.save("halo.png")
print("halo.png :", planche.size)
