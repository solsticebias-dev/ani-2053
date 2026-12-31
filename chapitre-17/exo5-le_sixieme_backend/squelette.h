#pragma once

#include "NKCanvas/Renderer/Core/NkIRenderer2D.h"

namespace nkentseu {
namespace renderer {

// Squelette d'un backend WebGPU : rien n'est dessine.
class NkWebGPURenderer2D final : public NkIRenderer2D {
public:
    using NkIRenderer2D::Draw;

    bool Initialize(NkIGraphicsContext *ctx) override {
        // A faire : recuperer le device et la file WebGPU du contexte.
        (void)ctx; return false;
    }
    void Shutdown() override {
        // A faire : liberer pipeline et tampons.
    }
    bool IsValid() const override {
        // A faire : vrai quand le pipeline existe.
        return false;
    }
    bool Begin() override {
        // A faire : creer l'encodeur de commandes de l'image.
        return false;
    }
    void End() override {
        // A faire : soumettre les commandes a la file.
    }
    bool IsInFrame() const override {
        // A faire : vrai entre Begin et End.
        return false;
    }
    void Flush() override {
        // A faire : envoyer le lot en cours.
    }
    void Clear(const NkColor2D &color) override {
        // A faire : couleur d'effacement de la passe.
        (void)color;
    }
    void SetView(const NkView2D &view) override {
        // A faire : mettre a jour la projection.
        (void)view;
    }
    NkView2D GetView() const override {
        // A faire : vue courante.
        return NkView2D{};
    }
    NkView2D GetDefaultView() const override {
        // A faire : vue pixel pour pixel.
        return NkView2D{};
    }
    void SetViewport(const NkRect2i &viewport) override {
        // A faire : viewport de la passe.
        (void)viewport;
    }
    NkRect2i GetViewport() const override {
        // A faire : viewport courant.
        return NkRect2i{};
    }
    void SetBlendMode(NkBlendMode mode) override {
        // A faire : choisir le pipeline de melange.
        (void)mode;
    }
    NkBlendMode GetBlendMode() const override {
        // A faire : mode courant.
        return NkBlendMode{};
    }
    void Draw(const NkSprite &sprite) override {
        // A faire : quad texture.
        (void)sprite;
    }
    void Draw(const NkText &text) override {
        // A faire : quads de glyphes.
        (void)text;
    }
    void DrawPoint(NkVec2f pos, const NkColor2D &color, float32 size) override {
        // A faire : petit quad.
        (void)pos; (void)color; (void)size;
    }
    void DrawLine(NkVec2f a, NkVec2f b, const NkColor2D &color, float32 thickness) override {
        // A faire : quad oriente.
        (void)a; (void)b; (void)color; (void)thickness;
    }
    void DrawRect(NkRect2f rect, const NkColor2D &color, float32 outline, const NkColor2D &outlineColor) override {
        // A faire : rectangle et contour.
        (void)rect; (void)color; (void)outline; (void)outlineColor;
    }
    void DrawFilledRect(NkRect2f rect, const NkColor2D &color) override {
        // A faire : deux triangles.
        (void)rect; (void)color;
    }
    void DrawCircle(NkVec2f center, float32 radius, const NkColor2D &color, uint32 segments, float32 outline, const NkColor2D &outlineColor) override {
        // A faire : eventail et contour.
        (void)center; (void)radius; (void)color; (void)segments; (void)outline; (void)outlineColor;
    }
    void DrawFilledCircle(NkVec2f center, float32 radius, const NkColor2D &color, uint32 segments) override {
        // A faire : eventail.
        (void)center; (void)radius; (void)color; (void)segments;
    }
    void DrawTriangle(NkVec2f a, NkVec2f b, NkVec2f c, const NkColor2D &color, float32 outline, const NkColor2D &outlineColor) override {
        // A faire : triangle et contour.
        (void)a; (void)b; (void)c; (void)color; (void)outline; (void)outlineColor;
    }
    void DrawFilledTriangle(NkVec2f a, NkVec2f b, NkVec2f c, const NkColor2D &color) override {
        // A faire : trois sommets au lot.
        (void)a; (void)b; (void)c; (void)color;
    }
    void DrawVertices(const NkVertex2D *vertices, uint32 vertexCount, const uint32 *indices, uint32 indexCount, const NkTexture *texture) override {
        // A faire : copier sommets et indices au lot.
        (void)vertices; (void)vertexCount; (void)indices; (void)indexCount; (void)texture;
    }
    NkRenderStats2D GetStats() const override {
        // A faire : compteurs de l'image.
        return NkRenderStats2D{};
    }
    void ResetStats() override {
        // A faire : remettre les compteurs a zero.
    }
    NkVec2f MapPixelToCoords(NkVec2i pixel) const override {
        // A faire : inverse de la projection.
        (void)pixel; return NkVec2f{};
    }
    NkVec2i MapCoordsToPixel(NkVec2f point) const override {
        // A faire : projection vers le pixel.
        (void)point; return NkVec2i{};
    }
};

} // namespace renderer
} // namespace nkentseu
