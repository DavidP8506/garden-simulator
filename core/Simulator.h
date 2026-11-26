#ifndef TRABALHOPOO_SIMULATOR_H
#define TRABALHOPOO_SIMULATOR_H


class Simulator {

    private:
        // esta var tal como a fx exit são static para serem usadas no commands sem ter de passar o obj pela função
        static bool statusExec;

    public:
        Simulator();
        ~Simulator();

        // inicializa o simulador e entra no loop principal
        void init();
        
        // termina a execução do simulador
        static void exit();
};


#endif //TRABALHOPOO_SIMULATOR_H