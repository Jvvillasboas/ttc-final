#include <iostream>
#include "MuMaterial.h"

using namespace std;

int main(void) {
    MuInit();

    int tons[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    int tomEscolhido = tons[Between(0, 11)];
    int paletaEscolhida = Between(0, 5);

    int paletas[6][4] = {
        {5, 3, 0, 4}, // VI - IV - I - V
        {0, 4, 5, 3}, // I - V - VI - IV
        {0, 3, 4, 0}, // I - IV - V - I
        {2, 5, 3, 4}, // III - VI - IV - V
        {0, 2, 3, 4}, // I - III - IV - V  
        {0, 1, 3, 0}  // I – II – IV – I
    };

    cout << "Tom: " << tomEscolhido << " | Paleta: " << paletaEscolhida << endl;

    // Acordes
    MuMaterial acordeBase, temp, matAcordes;
    acordeBase.MajorTriad(4.0); 

    for (int i = 0; i < 7; i++) {
        temp = acordeBase;
        temp.DiatonicTranspose(0, MAJOR_MODE, i, ASCENDING); 
        matAcordes += temp; 
    }

    MuMaterial acordesD = matAcordes.Segments(7);

    // Instrumentos e Oitavas
    int instrPiano = 1;
    int instrBaixo = 2;
    int instrPad = 3;
    int instrMelodia = 3;

    int OITAVA_PIANO = 0;        // C4
    int OITAVA_BAIXO = -24;      // C2
    int OITAVA_PAD = -12;        // C3
    int OITAVA_MELODIA = 12;     // C5

    int numCompassosCena = Between(10, 14);
    float durCompasso = 4.0; 

    MuMaterial trilha;
    trilha.AddVoices(4);
    trilha.SetInstrument(0, instrPiano);
    trilha.SetInstrument(1, instrBaixo);
    trilha.SetInstrument(2, instrPad);
    trilha.SetInstrument(3, instrMelodia);

    MuNote notaInicial;
    notaInicial.SetPitch(60 + tomEscolhido + OITAVA_MELODIA);
    notaInicial.SetInstr(instrMelodia);
    notaInicial.SetAmp(0.5);
    
    MuMaterial notaAnteriorMat;
    notaAnteriorMat.AddNote(notaInicial);

    int posicaoPaleta = 0;
    int ultimoGrau = 0; 
    //Para calcular a Tônica para o baixo
    int semitonsGrau[7] = {0, 2, 4, 5, 7, 9, 11};

    for (int cena = 0; cena < 3; cena++) {
        
        float volPiano = 0.30, volBaixo = 0.30, volPad = 0.0, volMelodia = 0.35; 

        if (cena == 1) { 
            volPiano = 0.45; volBaixo = 0.45; volPad = 0.25; volMelodia = 0.5; 
        } else if (cena == 2) { 
            volPiano = 0.30; volBaixo = 0.30; volPad = 0.10; volMelodia = 0.35; 
        }

        float tempoInicioCena = cena * (numCompassosCena * durCompasso);

        for (int c = 0; c < numCompassosCena; c++) {
            float tempoCompasso = tempoInicioCena + (c * durCompasso);
            
            int grauAcorde = paletas[paletaEscolhida][posicaoPaleta];
            
            bool ultimoCompasso = (cena == 2 && c == numCompassosCena - 1);
            if (ultimoCompasso) {
                ultimoGrau = grauAcorde;
            }

            float durPiano = durCompasso;
            float durBaixo = durCompasso;
            float durPad = durCompasso;

            if (ultimoCompasso && ultimoGrau == 0) {
                durPiano = 8.0; durBaixo = 8.0; durPad = 8.0;
            }

            MuMaterial acordeDoGrau = acordesD.GetVoice(grauAcorde);
            int distanciaTom = tomEscolhido;

            // Piano
            MuMaterial acordePiano = acordeDoGrau;
            acordePiano.Transpose(distanciaTom + OITAVA_PIANO);
            acordePiano.SetAmp(0, volPiano);
            acordePiano.Move(tempoCompasso);
            if (durPiano == 8.0) {
                for(int i = 0; i < acordePiano.NumberOfNotes(0); i++){
                    MuNote n = acordePiano.GetNote(0, i);
                    n.SetDur(8.0);
                    acordePiano.SetNote(0, i, n);
                }
            }
            trilha.Mix(0, acordePiano, 0);

            // Baixo
            int pitchBaixo = 60 + tomEscolhido + semitonsGrau[grauAcorde] + OITAVA_BAIXO;

                while (pitchBaixo > 48) pitchBaixo -= 12;
                while (pitchBaixo < 36) pitchBaixo += 12;

                    if (cena == 0) {
                     pitchBaixo += 7;
                    while (pitchBaixo > 48) pitchBaixo -= 12;
                    while (pitchBaixo < 36) pitchBaixo += 12;
            }

                MuNote notaBaixo;
                notaBaixo.SetPitch(pitchBaixo);
                notaBaixo.SetStart(tempoCompasso);
                notaBaixo.SetDur(durBaixo);
                notaBaixo.SetInstr(instrBaixo);
                notaBaixo.SetAmp(volBaixo);
                trilha.AddNote(1, notaBaixo);

            // Pad
            if (cena >= 1) { 
                MuMaterial acordePad = acordeDoGrau;
                acordePad.Transpose(distanciaTom + OITAVA_PAD); 
                acordePad.SetAmp(0, volPad); 
                acordePad.Move(tempoCompasso);
                if (durPad == 8.0) {
                    for(int i = 0; i < acordePad.NumberOfNotes(0); i++){
                        MuNote n = acordePad.GetNote(0, i);
                        n.SetDur(8.0);
                        acordePad.SetNote(0, i, n);
                    }
                }
                trilha.Mix(2, acordePad, 0);
            }

            // Melodia
            if (ultimoCompasso && ultimoGrau == 0) {
                // Sustentação da nota final
                MuNote notaFinal;
                notaFinal.SetPitch(60 + tomEscolhido + OITAVA_MELODIA); 
                notaFinal.SetStart(tempoCompasso);
                notaFinal.SetDur(8.0);
                notaFinal.SetInstr(instrMelodia);
                notaFinal.SetAmp(volMelodia);
                trilha.AddNote(3, notaFinal);
            } else {
                MuMaterial acordeColapsado = acordeDoGrau;
                acordeColapsado.Transpose(distanciaTom + OITAVA_PIANO);
                acordeColapsado.ColapsePitch();

                for (int t = 0; t < 4; t++) {
                    float tempoNota = tempoCompasso + (t * 1.0);
                    bool ehTempoForte = (t == 0 || t == 2); // Pulsos fortes: 1 e 3
                    bool fimDeFrase = (t == 3);           // Último pulso

                    // Pausa (respiro)
                    bool fazerPausa = false;
                    if (fimDeFrase && !ultimoCompasso) {
                        if (Between(1, 100) <= 60) fazerPausa = true;
                    } 
                    else if (!ehTempoForte) {
                        if (Between(1, 100) <= 40) fazerPausa = true;
                    }

                    if (fazerPausa) continue;

                    // Movimentação melódica
                    int r = Between(1, 100);
                    int movimentoGraus = 0;
                    if (r <= 60) movimentoGraus = (Between(0,1) == 0) ? 1 : -1;
                    else if (r <= 80) movimentoGraus = (Between(0,1) == 0) ? 2 : -2;
                    else movimentoGraus = 0;

                    MuMaterial tempMelodia = notaAnteriorMat;
                    if (movimentoGraus >= 0) {
                        tempMelodia.DiatonicTranspose(tomEscolhido, MAJOR_MODE, movimentoGraus, ASCENDING);
                    } else {
                        tempMelodia.DiatonicTranspose(tomEscolhido, MAJOR_MODE, -movimentoGraus, DESCENDING);
                    }

                    MuNote novaNota = tempMelodia.GetNote(0);
                    int pitchNova = novaNota.Pitch();

                    // Para manter a melodia dentro da faixa desejada (C5 a C6)
                    while (pitchNova > 60 + tomEscolhido + OITAVA_MELODIA + 12) pitchNova -= 12;
                    while (pitchNova < 60 + tomEscolhido + OITAVA_MELODIA) pitchNova += 12;

                    // CONSERTO HARMÔNICO (Só nos tempos fortes)
                    if (ehTempoForte) {
                        int pCentral = (pitchNova % 12) + 60;
                        if (!acordeColapsado.Contains(0, pCentral)) {
                            int melhorPitch = pitchNova;
                            int menorDist = 100;
                            
                            for (int oit = -12; oit <= 12; oit += 12) {
                                for (int n = 0; n < acordeColapsado.NumberOfNotes(0); n++) {
                                    int pitchAcorde = acordeColapsado.GetNote(0, n).Pitch() + oit;
                                    int dist = abs(pitchAcorde - pitchNova);
                                    if (dist < menorDist) {
                                        menorDist = dist;
                                        melhorPitch = pitchAcorde;
                                    }
                                }
                            }
                            while (melhorPitch > 60 + tomEscolhido + OITAVA_MELODIA + 12) melhorPitch -= 12;
                            while (melhorPitch < 60 + tomEscolhido + OITAVA_MELODIA) melhorPitch += 12;
                            pitchNova = melhorPitch;
                        }
                    }

                    novaNota.SetPitch(pitchNova);
                    notaAnteriorMat.Clear();
                    notaAnteriorMat.AddNote(novaNota);
                    novaNota.SetStart(tempoNota);
                    novaNota.SetInstr(instrMelodia);
                    novaNota.SetAmp(volMelodia);
                    novaNota.SetDur(0.9);
                    trilha.AddNote(3, novaNota);
                }
            }

            // Ultimo acorde/nota - finalização
            if (ultimoCompasso && ultimoGrau != 0) {
                float tempoTonica = tempoCompasso + durCompasso;

                MuMaterial acordeTonica = acordesD.GetVoice(0);
                acordeTonica.Transpose(distanciaTom + OITAVA_PIANO);
                for(int i = 0; i < acordeTonica.NumberOfNotes(0); i++){
                    MuNote n = acordeTonica.GetNote(0, i);
                    n.SetDur(8.0);
                    acordeTonica.SetNote(0, i, n);
                }
                acordeTonica.SetAmp(0, volPiano);
                acordeTonica.Move(tempoTonica);
                trilha.Mix(0, acordeTonica, 0);

                int pitchBaixoTon = 60 + tomEscolhido + OITAVA_BAIXO;
                while (pitchBaixoTon > 48) pitchBaixoTon -= 12;
                while (pitchBaixoTon < 36) pitchBaixoTon += 12;
                
                MuNote baixoTon;
                baixoTon.SetPitch(pitchBaixoTon);
                baixoTon.SetStart(tempoTonica);
                baixoTon.SetDur(8.0);
                baixoTon.SetInstr(instrBaixo);
                baixoTon.SetAmp(volBaixo);
                trilha.AddNote(1, baixoTon);

                if (cena >= 1) {
                    MuMaterial padTonica = acordesD.GetVoice(0);
                    padTonica.Transpose(distanciaTom + OITAVA_PAD);
                    for(int i = 0; i < padTonica.NumberOfNotes(0); i++){
                        MuNote n = padTonica.GetNote(0, i);
                        n.SetDur(8.0);
                        padTonica.SetNote(0, i, n);
                    }
                    padTonica.SetAmp(0, volPad);
                    padTonica.Move(tempoTonica);
                    trilha.Mix(2, padTonica, 0);
                }

                MuNote notaFinal;
                notaFinal.SetPitch(60 + tomEscolhido + OITAVA_MELODIA); 
                notaFinal.SetStart(tempoTonica);
                notaFinal.SetDur(8.0);
                notaFinal.SetInstr(instrMelodia);
                notaFinal.SetAmp(volMelodia);
                trilha.AddNote(3, notaFinal);
            }

            posicaoPaleta++;
            if (posicaoPaleta >= 4) posicaoPaleta = 0;
        }
    }

    trilha.Show();
    trilha.PlaybackWithCsound("trilha"); 
    
    return 0;
}