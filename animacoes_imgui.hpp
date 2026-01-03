#pragma once
#include <imgui.h>
#include <imgui_internal.h>
#include <vector>
#include <map>
#include <random>

using namespace ImGui;

// Implementação local de Lerp para evitar conflitos com imgui_internal.h
namespace AnimUtils {
    template<typename T> 
    static inline T Lerp(T a, T b, float t) { return (T)(a + (b - a) * t); }

    // Sobrecarga específica para ImVec4 (evita erro de falta de operadores matemáticos)
    static inline ImVec4 Lerp(const ImVec4& a, const ImVec4& b, float t) {
        return ImVec4(
            a.x + (b.x - a.x) * t,
            a.y + (b.y - a.y) * t,
            a.z + (b.z - a.z) * t,
            a.w + (b.w - a.w) * t
        );
    }
}

// --- 1. SISTEMA DE PARTÍCULAS (PARA CHECKBOX E SLIDER) ---
namespace ParticleSystem {
    struct Particle {
        float posX, posY, velocityX, velocityY;
        int lifespan;
        int flag;
        Particle() : posX(0), posY(0), velocityX(0), velocityY(0), lifespan(0), flag(0) {}
    };

    const int MAX_PARTICLES = 512;
    inline Particle particles[MAX_PARTICLES];

    // Cores Neon (Ajustadas para o tema ROSA NEON)
    inline ImColor main_color(255, 20, 147);    // DeepPink
    inline ImColor accent_color(255, 105, 180); // HotPink

    inline void AddParticle(ImVec2 origin, float flag = 0) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            if (particles[i].lifespan == 0) {
                particles[i].posX = origin.x;
                particles[i].posY = origin.y;
                particles[i].velocityX = ((float)rand() / RAND_MAX) * 3.0f - 1.5f;
                particles[i].velocityY = ((float)rand() / RAND_MAX) * 1.5f - (flag ? 4.0f : 1.0f);
                particles[i].lifespan = rand() % (flag ? 250 : 299);
                particles[i].flag = (int)flag;
                break;
            }
        }
    }

    inline void RenderParticles(ImDrawList* drawList) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            Particle& p = particles[i];
            if (p.lifespan > 0) {
                p.posX += p.velocityX;
                p.posY += p.velocityY;
                p.velocityY += 0.015f;
                p.lifespan--;

                float scale = ((float)rand() / RAND_MAX * 3.0f + 0.1f);
                ImVec2 points[4];
                for (int j = 0; j < 4; j++) {
                    float angle = 2.0f * IM_PI * j / 4.0f;
                    points[j].x = p.posX + cos(angle) * scale;
                    points[j].y = p.posY + sin(angle) * scale;
                }

                ImColor col = (rand() % 2 == 0) ? main_color : accent_color;
                // Efeito Neon Melhorado (Mais vibrante e clean)
                for (int j = 4; j > 0; j--) {
                    ImColor shadow_col = col;
                    shadow_col.Value.w = (0.15f / (float)j);
                    drawList->AddCircleFilled(ImVec2(p.posX, p.posY), scale + (j * 3.5f), shadow_col, 16);
                }
                drawList->AddConvexPolyFilled(points, 4, ImColor(255, 255, 255, 255)); // Núcleo branco para brilho neon
                drawList->AddPolyline(points, 4, col, ImDrawFlags_Closed, 1.5f); // Borda colorida
            }
        }
    }
}

// --- 2. LÓGICA DE TRANSIÇÃO DE ABAS (SALA) ---
namespace TabTransition {
    inline float fTabOffset = 0.0f;
    inline bool bTabState = false;
    inline int iTabTarget = 0;
    inline int iCurrentTab = 0;

    inline void Update(float deltaTime) {
        float speed = deltaTime * 12.0f;
        // Interpolação para o efeito de "subida/descida"
        fTabOffset = AnimUtils::Lerp(fTabOffset, bTabState ? 700.0f : 0.0f, speed);

        if (fTabOffset > 695.0f && bTabState) {
            iCurrentTab = iTabTarget;
            bTabState = false;
        }
    }

    // Como usar no seu código:
    // if (BotaoTabClicado) { bTabState = true; iTabTarget = novo_index; }
    // ImGui::SetCursorPos(ImVec2(pos_x, pos_y + fTabOffset));
}

// --- 3. EFEITO NEON (GRADIENTE E SOMBRA) ---
namespace NeonEffects {
    inline void DrawNeonRect(ImDrawList* drawList, ImVec2 min, ImVec2 max, ImColor col1, ImColor col2, float rounding, float shadow_intensity) {
        // Simulação de sombra se AddShadowRect não existir
        for (int i = 5; i > 0; i--) {
            ImColor shadow_col = col1;
            shadow_col.Value.w = (0.05f * shadow_intensity * (6 - i));
            drawList->AddRect(min - ImVec2(i, i), max + ImVec2(i, i), shadow_col, rounding, 0, 1.5f);
        }

        int vtx_idx_0 = drawList->VtxBuffer.Size;
        // Retângulo base
        drawList->AddRectFilled(min, max, ImColor(1.0f, 1.0f, 1.0f, 1.0f), rounding);
        int vtx_idx_1 = drawList->VtxBuffer.Size;
        
        // Aplica o gradiente neon nos vértices recém-criados
        ImGui::ShadeVertsLinearColorGradientKeepAlpha(drawList, vtx_idx_0, vtx_idx_1, min, max, col1, col2);
    }
}
