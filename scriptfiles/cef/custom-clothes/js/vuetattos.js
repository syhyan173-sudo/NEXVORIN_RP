
const app = new Vue({
    el: '#apptattos',
    data: {                        
        //Feminino
        //PERNAS
        TattoPernaEsquerdaF: [
            {
              label: 'Kaki Kiri',
              default: 0,
              max: 26,
              min: 0,
              id: 'TattoPernaEsquerdaF'
            }
        ],
        TattoPernaDireitaF: [
            {
              label: 'Kaki Kanan',
              default: 0,
              max: 26,
              min: 0,
              id: 'TattoPernaDireitaF'
            }
        ],

        //BRACOS
        TattoBracoEsquerdoF: [
            {
              label: 'Lengan Kiri',
              default: 0,
              max: 38,
              min: 0,
              id: 'TattoBracoEsquerdoF'
            }
        ],
        TattoBracoDireitoF: [
            {
              label: 'Lengan Kanan',
              default: 0,
              max: 38,
              min: 0,
              id: 'TattoBracoDireitoF'
            }
        ],

        //COSTAS
        TattoCostasF: [
            {
              label: 'Punggung',
              default: 0,
              max: 33,
              min: 0,
              id: 'TattoCostasF'
            }
        ],
        
        //PEITO
        TattoPeitoF: [
            {
              label: 'Dada',
              default: 0,
              max: 30,
              min: 0,
              id: 'TattoPeitoF'
            }
        ],



        //Masculino
        //PERNAS
        TattoPernaEsquerdaM: [
            {
              label: 'Kaki Kiri',
              default: 0,
              max: 26,
              min: 0,
              id: 'TattoPernaEsquerdaM'
            }
        ],
        TattoPernaDireitaM: [
            {
              label: 'Kaki Kanan',
              default: 0,
              max: 26,
              min: 0,
              id: 'TattoPernaDireitaM'
            }
        ],

        //BRACOS
        TattoBracoEsquerdoM: [
            {
              label: 'Lengan Kiri',
              default: 0,
              max: 38,
              min: 0,
              id: 'TattoBracoEsquerdoM'
            }
        ],
        TattoBracoDireitoM: [
            {
              label: 'Lengan Kanan',
              default: 0,
              max: 38,
              min: 0,
              id: 'TattoBracoDireitoM'
            }
        ],

        //COSTAS
        TattoCostasM: [
            {
              label: 'Punggung',
              default: 0,
              max: 16,
              min: 0,
              id: 'TattoCostasM'
            }
        ],
        
        //PEITO
        TattoPeitoM: [
            {
              label: 'Dada',
              default: 0,
              max: 25,
              min: 0,
              id: 'TattoPeitoM'
            }
        ],

    }
})