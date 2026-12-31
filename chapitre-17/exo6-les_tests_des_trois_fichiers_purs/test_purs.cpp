#include "NkRef/NkRefFile.h"
#include <cstdio>

using namespace nkref;

static int numero = 0, echecs = 0;
static void verifie(bool ok, const char *nom) {
    ++numero;
    if (!ok) ++echecs;
    std::printf("%02d %s : %s\n", numero, nom, ok ? "OK" : "ECHEC");
}
static bool proche(float a, float b) { return a - b < 0.001f && b - a < 0.001f; }
static bool proche(const NkVec2f &a, const NkVec2f &b) { return proche(a.x, b.x) && proche(a.y, b.y); }

int main() {
    const NkVec2f vp{800.f, 600.f}, px{100.f, 50.f};
    NkRefView v;
    v.center = {10.f, -5.f};
    v.zoom = 2.f;
    verifie(proche(v.WorldToPixel(v.PixelToWorld(px, vp), vp), px), "aller-retour pixel monde pixel");
    verifie(proche(v.PixelToWorld({400.f, 300.f}, vp), v.center), "le milieu de la vue est le centre");
    verifie(proche(v.PixelToWorld({402.f, 300.f}, vp), {11.f, -5.f}), "deux pixels valent une unite a zoom 2");
    const NkVec2f avant = v.PixelToWorld(px, vp);
    v.ZoomAtPixel(3.f, px, vp);
    verifie(proche(v.PixelToWorld(px, vp), avant), "le point sous le curseur ne bouge pas au zoom");
    verifie(proche(v.zoom, 6.f), "le zoom est multiplie");
    v.ZoomAtPixel(1000.f, px, vp);
    verifie(proche(v.zoom, 64.f), "le zoom maximal est 64");
    v.ZoomAtPixel(0.000001f, px, vp);
    verifie(proche(v.zoom, 0.02f), "le zoom minimal est 0.02");
    v.Reset();
    verifie(proche(v.zoom, 1.f) && proche(v.center, {0.f, 0.f}), "la remise a zero");
    v.zoom = 2.f;
    v.PanByPixels(10.f, -4.f);
    verifie(proche(v.center, {-5.f, 2.f}), "le deplacement suit la main");

    NkRefBoard b;
    const nkentseu::uint32 id1 = b.AddItem({0.f, 0.f}, 100, 50, "a.png");
    const nkentseu::uint32 id2 = b.AddItem({20.f, 0.f}, 100, 50, "b.png");
    verifie(b.items.Size() == 2 && id1 != id2, "deux images, deux identifiants");
    verifie(b.HitTest({10.f, 0.f}) == 1, "le clic prend l'image du dessus");
    verifie(b.HitTest({500.f, 500.f}) == -1, "le clic dans le vide ne prend rien");
    b.items[0].rotationDeg = 90.f;
    verifie(NkRefBoard::Contains(b.items[0], {0.f, 45.f}), "la rotation est prise en compte");
    b.items[0].rotationDeg = 0.f;
    b.Select(0, false);
    verifie(b.items[0].selected && !b.items[1].selected && b.active == 0, "selection simple");
    b.Select(1, true);
    verifie(b.items[0].selected && b.items[1].selected, "selection ajoutee");
    b.ClearSelection();
    verifie(!b.HasSelection() && b.active == -1, "tout deselectionner");
    b.SelectInRect({69.f, 24.f}, {60.f, -1.f}, false);
    verifie(!b.items[0].selected && b.items[1].selected, "rectangle trace a l'envers");
    b.MoveSelected({5.f, 7.f});
    verifie(proche(b.items[1].pos, {25.f, 7.f}) && proche(b.items[0].pos, {0.f, 0.f}), "seule la selection bouge");
    b.MirrorSelected(true);
    verifie(b.items[1].mirrorX && !b.items[1].mirrorY, "miroir horizontal");
    b.MirrorSelected(true);
    verifie(!b.items[1].mirrorX, "deux miroirs s'annulent");
    NkVector<nkentseu::int32> otes;
    b.RemoveSelected(otes);
    verifie(b.items.Size() == 1 && otes.Size() == 1 && otes[0] == 1, "suppression de la selection");
    b.AddItem({300.f, 0.f}, 80, 80, "c.png");
    b.ClearSelection();
    b.Pack(10.f);
    NkVec2f c0[4], c1[4];
    NkRefBoard::Corners(b.items[0], c0);
    NkRefBoard::Corners(b.items[1], c1);
    verifie(c0[2].x <= c1[0].x || c1[2].x <= c0[0].x || c0[2].y <= c1[0].y || c1[2].y <= c0[0].y,
            "le rangement ne superpose pas");
    b.BeginStroke(1, 2, 3, 4.f, {0.f, 0.f});
    b.AppendStrokePoint({10.f, 0.f}, 2.f);
    b.AppendStrokePoint({10.5f, 0.f}, 2.f);
    verifie(b.strokes[0].points.Size() == 2, "les points trop proches sont ecartes");

    b.items[0].mirrorY = true;
    b.items[0].rotationDeg = 30.f;
    const uint8 octets[3] = {9, 8, 7};
    NkRefFileImage images[2];
    images[0].data = octets;
    images[0].size = 3;
    NkVector<uint8> a1, a2;
    v.center = {3.f, 4.f};
    NkRefSerialize(a1, b, images, v, true);
    NkRefSerialize(a2, b, images, v, true);
    bool memes = a1.Size() == a2.Size();
    for (usize i = 0; memes && i < a1.Size(); ++i) memes = a1[i] == a2[i];
    verifie(memes, "deux ecritures donnent les memes octets");
    NkVector<NkRefLoadedItem> lus;
    NkVector<NkRefStroke> traits;
    NkRefView lue;
    bool sombre = false, grille = false;
    const bool ok = NkRefDeserialize(a1.Data(), a1.Size(), lus, traits, lue, sombre, grille);
    verifie(ok && lus.Size() == 2 && traits.Size() == 1, "relecture : images et traits");
    verifie(ok && proche(lue.center, v.center) && proche(lue.zoom, v.zoom), "relecture : la vue");
    verifie(ok && sombre && grille, "relecture : theme et grille");
    verifie(ok && proche(lus[0].item.pos, b.items[0].pos) && proche(lus[0].item.rotationDeg, 30.f), "relecture : place");
    verifie(ok && lus[0].item.mirrorY && !lus[0].item.mirrorX, "relecture : miroirs");
    verifie(ok && lus[0].src.Size() == 3 && lus[0].src[2] == 7, "relecture : octets de l'image");
    verifie(ok && traits[0].r == 1 && traits[0].b == 3 && traits[0].points.Size() == 2, "relecture : le trait");
    verifie(!NkRefDeserialize(a1.Data(), a1.Size() - 3, lus, traits, lue, sombre, grille), "fichier coupe refuse");
    a2[0] = 'X';
    verifie(!NkRefDeserialize(a2.Data(), a2.Size(), lus, traits, lue, sombre, grille), "mauvaise signature refusee");

    NkRefView g;
    g.zoom = 16.f;
    verifie(proche(g.GridSpacing(8.f), 0.5f), "grille : la borne exacte est acceptee");
    NkRefBoard m;
    m.AddItem({0.f, 0.f}, 10, 10, "x");
    m.AddItem({0.f, 0.f}, 10, 10, "y");
    m.Select(0, false);
    m.RaiseActive(true);
    verifie(m.active == 1, "l'image montee reste l'image active");
    m.BeginStroke(0, 0, 0, 1.f, {0.f, 0.f});
    m.AppendStrokePoint({2.f, 0.f}, 2.f);
    verifie(m.strokes[0].points.Size() == 2, "un point a la distance minimale est garde");
    NkVector<uint8> sans;
    m.ClearStrokes();
    NkRefFileImage vides[2];
    NkRefSerialize(sans, m, vides, v, false, false);
    bool g2 = true, s2 = true;
    const bool ok2 = NkRefDeserialize(sans.Data(), sans.Size(), lus, traits, lue, s2, g2);
    verifie(ok2 && !g2 && !s2, "relecture : grille cachee et theme clair");
    if (echecs == 0) std::printf("TOUS LES TESTS PASSENT\n");
    return echecs ? 1 : 0;
}
