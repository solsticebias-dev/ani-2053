#include "NKGraph/NkGraphDocument.h"
#include <cstdio>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::graph;

static float run(bool withConversion, bool verbose) {
    NkGraphDocument doc;
    const uint32 root = doc.AddGraph("principal");
    doc.SetRoot(root);
    NkNodeGraph &g = doc.GraphAt(root);
    const NkTypeId reel = g.RegisterType("reel");
    const NkTypeId texte = g.RegisterType("texte");
    if (withConversion) g.AllowConversion(reel, texte);

    const NkSocketDir in = NkSocketDir::NK_SocketDir_Input;
    const NkSocketDir out = NkSocketDir::NK_SocketDir_Output;
    const NkSocketFamily exec = NkSocketFamily::NK_SocketFamily_Exec;

    const NkNodeId evenement = g.AddNode("evenement");
    g.AddSocket(evenement, "apres", reel, out, exec);
    const NkNodeId addition = g.AddNode("addition");
    g.AddSocket(addition, "A", reel, in);
    g.AddSocket(addition, "B", reel, in);
    g.AddSocket(addition, "resultat", reel, out);
    g.SetSocketDefault(addition, "A", in, NkValueReal(reel, 2.f));
    g.SetSocketDefault(addition, "B", in, NkValueReal(reel, 3.f));
    const NkNodeId afficher = g.AddNode("afficher");
    g.AddSocket(afficher, "avant", reel, in, exec);
    g.AddSocket(afficher, "texte", texte, in);

    const NkLinkError e1 = g.Connect(evenement, "apres", afficher, "avant");
    const NkLinkError e2 = g.Connect(addition, "resultat", afficher, "texte");
    NkEvalPlan plan;
    const NkPlanError pe = doc.BuildPlan(plan);
    if (verbose) {
        std::printf("Connect apres->avant : %s\n", NkLinkErrorName(e1));
        std::printf("Connect resultat->texte : %s\n", NkLinkErrorName(e2));
        std::printf("BuildPlan : %s, etapes : %u\n", NkPlanErrorName(pe), plan.Size());
    }

    std::vector<float> value(plan.Size(), 0.f);
    float shown = 0.f;
    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep &step = plan.steps[i];
        const NkNode *node = doc.GraphAt(step.graph).Find(step.node);
        const bool isSum = step.node == addition;
        for (uint32 k = 0; k < (uint32)step.inputs.Size(); ++k) {
            const NkEvalInput &input = step.inputs[k];
            const NkSocket &socket = node->sockets[(uint32)input.dstSocket];
            if (socket.family == exec) continue;
            float v = 0.f;
            if (input.srcStep != NK_EVAL_NO_SOURCE) v = value[input.srcStep];
            else if (socket.defaultValue.IsSet() && socket.defaultValue.numbers.Size() > 0)
                v = socket.defaultValue.numbers[0];
            if (isSum) value[i] += v;
            else if (step.node == afficher) shown = v;
        }
    }
    return shown;
}

int main() {
    const float through = run(false, false);
    const float alone = 2.f + 3.f;
    std::printf("par le graphe : %g\n", through);
    std::printf("le noeud seul : %g\n", alone);
    if (through != alone) {
        run(false, true);
        std::printf("apres correction : %g\n", run(true, false));
    } else {
        std::printf("apres correction : %g\n", through);
    }
    return 0;
}
