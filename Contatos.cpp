// AED1
#include <iostream>
#include <string>
#include <fstream>

class Contato{
    private:
        static const int MAX = 10;
        std::string nome;
        std::string telefone[MAX];
        int qut_telefone;

        /* ------------------------- FUNCTIONS ------------------------- */
        bool ValidPhone(std::string valor){
            bool valido = true;
            int tamanho = valor.length();       //pega tamanho da string pro loop
            int i = 0;

            if (tamanho <= 0){                  //se tamanho nao for maior que 0 -> invalido.
                valido = false;
            }
            while (i < tamanho && valido){
                char c = valor[i];
                if ( !((c >= '0' && c <= '9') || c == '-') ){
                    valido = false;             //se nao for numero ou hifen, invalida o numero.
                }
                i = i + 1;
            }
            return valido;
        }
    
    public:
        Contato(){
            nome = " ";
            qut_telefone = 0;
            for (int i = 0; i < MAX; i = i + 1){
                telefone[i] = " ";
            }
        }
        Contato(std::string nomeInicial, std::string tel1, std::string tel2){
            nome = nomeInicial;
            telefone[0] = tel1;
            telefone[1] = tel2;
            qut_telefone = 2;              //comeca com 2 telefones
            for(int i = 2; i < MAX; i++){
                telefone[i] = " ";
            }
        }
        /* ------------------------- FUNCTIONS ------------------------- */
        void readName(std::string etiqueta){
            std::string entrada;
            bool nomeInvalido = true;       //controlar quando ou nao sair do loop
            while (nomeInvalido){
                std::cout << etiqueta;
                std::getline(std::cin, entrada);

                if (!entrada.empty()){      //se a entrada nao estiver vazia
                    nome = entrada;         //guardar o nome
                    nomeInvalido = false;   //sair do loop
                }
                else{
                    std::cout << "\nErro. O nome nao pode ser vazio!\n" << std::endl;
                }
            }
        }
        void readPhone(std::string etiqueta){
            std::string entrada;
            bool telefoneInvalido = true;   //controlar quando ou nao sair do loop
            while (telefoneInvalido){
                std::cout << etiqueta;
                std::getline(std::cin, entrada);

                if (!entrada.empty()){      //se a entrada nao estiver vazia
                    //guarda na prox posicao livre do arranjo
                    telefone[qut_telefone] = entrada;
                    qut_telefone = qut_telefone + 1;     //incrmenta a quantidade
                    telefoneInvalido = false; //sair do loop
                }
                else{
                    std::cout << "\nErro. O telefone nao pode ser vazio!\n" << std::endl;
                }
            }
        }
        int phones(){
            return qut_telefone;
        }
        void readFile(std::string nomeArquivo){
            std::ifstream arquivo;
            arquivo.open(nomeArquivo);      //abre arquivo para leitura
            
            if (arquivo.is_open()){
                int quantidade;
                std::string nomeLido;

                arquivo >> quantidade;      //le o tamanho gravado no inicio do arquivo
                arquivo.ignore();           //limpa o \n apos ler o numero

                std::getline(arquivo, nomeLido);
                
                if (!nomeLido.empty()){
                    nome = nomeLido;
                    qut_telefone = quantidade; //atualiza a quantidade baseada no arquivo
                    
                    //le todos os telefones que estiverem registrados no arquivo
                    for(int i = 0; i < qut_telefone; i++){
                        std::getline(arquivo, telefone[i]);
                    }

                    arquivo.close();
                    std::cout << "\nDados carregados com sucesso!" << std::endl;
                    
                    //exibicao
                    std::cout << "\nDados Carregados no Objeto" << std::endl;
                    std::cout << "Nome: " << nome << std::endl;
                    std::cout << "Quantidade de Telefones: " << qut_telefone << std::endl;
                    for(int i = 0; i < qut_telefone; i++){
                        std::cout << "Telefone [" << i + 1 << "]: " << telefone[i] << std::endl;
                    }
                }
                else{
                    std::cout << "\nErro. O arquivo contem dados invalidos." << std::endl;
                    arquivo.close();
                }
            }
            else{
                std::cout << "\nErro. Nao foi possivel abrir o arquivo." << std::endl;
            }
        }
        void writeFile(std::string nomeArquivo){
            std::ofstream arquivo;
            arquivo.open(nomeArquivo);          //abre arquivo para escrever / sobrescrever
            
            if (arquivo.is_open()){
                arquivo << qut_telefone << std::endl;      //gravar quantidade de telefones
                
                // Grava dados
                arquivo << nome << std::endl;
                for(int i = 0; i < qut_telefone; i++){
                    arquivo << telefone[i] << std::endl;
                }
                
                arquivo.close();
                std::cout << "\nDados gravados no arquivo " << nomeArquivo << " com sucesso!" << std::endl;
            }
            else {
                std::cout << "\nErro. Nao foi possivel abrir o arquivo para escrita." << std::endl;
            }
        }
        void setPhone2a(std::string etiqueta){
            if (qut_telefone == 1){
                char resposta;
                std::cout << "O contato so possui um telefone. Deseja acrescentar mais um numero? (s/n): ";
                std::cin >> resposta;
                std::cin.get();
                if (resposta == 's' || resposta == 'S'){
                    std::string novoNumero;
                    std::cout << etiqueta;
                    std::getline(std::cin, novoNumero);
                    
                    telefone[1] = novoNumero;
                    qut_telefone = 2;
                    std::cout << "Segundo telefone acrescentado com sucesso!" << std::endl;
                }
                else {
                    std::cout << "Operacao cancelada." << std::endl;
                }
            }
            else {
                std::string novoNumero;
                std::cout << etiqueta;
                std::getline(std::cin, novoNumero);
                
                telefone[1] = novoNumero;
                if(qut_telefone < 2) qut_telefone = 2;
                std::cout << "Valor atribuido ao segundo telefone com sucesso!" << std::endl;
            }
        }
        void setPhone2b(std::string novoNumero){
            if (qut_telefone < 2){
                std::cout << "\nErro. O contato nao possui dois telefones." << std::endl;
            }
            else {
                telefone[1] = novoNumero;
                std::cout << "Segundo telefone alterado com sucesso!" << std::endl;
            }
        }
        void setPhone2c(std::string valorVazio){
            if (qut_telefone < 2){
                std::cout << "\nErro. O contato nao possui dois telefones." << std::endl;
            }
            else {
                telefone[1] = valorVazio;
                qut_telefone = 1;
                std::cout << "Segundo telefone removido com sucesso!" << std::endl;
            }
        }
        /* ------------------------ METHODS ------------------------ */
        void metodo01(){
            //identificar
            std::cout << "\nMetodo 01\n" << std::endl;
            //funcao
            readName("Nome: ");
            //exibicao
            std::cout << "\nNome Atual: " << nome << std::endl;
            // encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo02(){
            //identificar
            std::cout << "\nMetodo 02\n" << std::endl;
            //funcao
            readPhone("Telefone: ");
            //exibicao 
            std::cout << "\nNome Atual: " << nome << std::endl;
            std::cout << "Quantidade de Telefones: " << qut_telefone << std::endl;
            for(int i = 0; i < qut_telefone; i++){
                std::cout << "Telefone [" << i + 1 << "]: " << telefone[i] << std::endl;
            }
            // encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo03(){
            //identificar
            std::cout << "\nMetodo 03" << std::endl;
            //teste
            if (qut_telefone > 0) {
                bool OK = ValidPhone(telefone[0]);
                //exibicao
                std::cout << "\nTestando validacao do telefone: \n" << telefone[0] << std::endl;
                if (OK){
                    std::cout << "\nResultado: Telefone Valido!" << std::endl;
                } else {
                    std::cout << "\nResultado: Telefone Invalido!" << std::endl;
                }
            } else {
                std::cout << "\nNenhum telefone cadastrado para testar." << std::endl;
            }
            // encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo04(){
            //identificar
            std::cout << "\nMetodo 04" << std::endl;
            //funcao
            readFile("Pessoa1.txt");
            // encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo05(){
            //identificar
            std::cout << "\nMetodo 05" << std::endl;
            //funcao
            writeFile("Pessoa1.txt");
            // encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo06(){
            //identificar
            std::cout << "\nMetodo 06" << std::endl;
            //exibicao
            std::string segundoTelefone;
            std::cout << "Digite um segundo telefone para o teste: ";
            std::getline(std::cin, segundoTelefone);

            std::string tel1 = (qut_telefone > 0) ? telefone[0] : "99999-1111";
            std::string nomeAtual = (nome != " ") ? nome : "Contato Teste";

            //funcao
            Contato contato1(nomeAtual, tel1, segundoTelefone);
            
            //exibicao
            std::cout << "\nNovo objeto criado via Construtor com Parametros!" << std::endl;
            std::cout << "\nNome do contato1: " << contato1.nome << std::endl;
            std::cout << "\nTelefone 1 do contato1: " << contato1.telefone[0] << std::endl;
            std::cout << "\nTelefone 2 do contato1: " << contato1.telefone[1] << std::endl;
            
            //encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo07(){
            //identificar
            std::cout << "\nMetodo 07" << std::endl;
            
            //funcao pega o valor do contador privado
            int n = phones();
            //exibicao
            std::cout << "\nVerificando a quantidade de telefones associados..." << std::endl;
            std::cout << "O contato atual possui: " << n << " telefone(s)." << std::endl;
            //encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo08(){
            //identificar
            std::cout << "\nMetodo 08" << std::endl;
            //funcao
            setPhone2a("Digite o numero para o segundo telefone: ");
            std::cout << "Quantidade atual de telefones no objeto: " << qut_telefone << std::endl;
            //encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo09(){
            //identificar
            std::cout << "\nMetodo 09" << std::endl;
            //exibicao
            std::string novoNum;
            std::cout << "Digite o novo valor do segundo telefone: ";
            std::getline(std::cin, novoNum);
            //funcao
            setPhone2b(novoNum);
            //encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
        void metodo10(){
            //identificar
            std::cout << "\nMetodo 10" << std::endl;
            //funcao
            setPhone2c("");
            std::cout << "Quantidade atual de telefones no objeto: " << qut_telefone << std::endl;
            //encerrar
            std::cout << "\nApertar ENTER para continuar" << std::endl;
            std::cin.get ( );
        }
};

int main ( void )
{
    // definir dados
    int opcao = 0;

    Contato contato;

    // identificar
    std::cout << "\n915736_AED1\n" << std::endl;
    // acoes
       // repetir
       do
       {
        // ler opcao do teclado
        std::cout << "Qual a opcao? ";
        std::cin  >>  opcao; 
        std::cin.get  ( );
        // mostrar valor lido
        std::cout << "opcao = " 
                  << opcao 
                  << std::endl;
        // escolher opcao
        switch ( opcao )
        {
           case  0: /* nada */     break;
           case  1: contato.metodo01 ( ); break;
           case  2: contato.metodo02 ( ); break;
           case  3: contato.metodo03 ( ); break;
           case  4: contato.metodo04 ( ); break;
           case  5: contato.metodo05 ( ); break;
           case  6: contato.metodo06 ( ); break;
           case  7: contato.metodo07 ( ); break;
           case  8: contato.metodo08 ( ); break;
           case  9: contato.metodo09 ( ); break;
           case 10: contato.metodo10 ( ); break;
           default: std::cout 
                       << "\nERRO: Opcao invalida.\n"
                       << std::endl;
           break;
        }
       } while ( opcao != 0 );
    // encerrar
    std::cout << "\nApertar ENTER para terminar\n"
              << std::endl;
    std::cin.get ( );
    return ( 0 );
}
