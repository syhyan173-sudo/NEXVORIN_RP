
const app = new Vue({
    el: '#appshops',
    data: {                
        // FEMININO
        Camisetaf1: [
          {
            label: 'Bikini',
            default: 0,
            max: 12,
            min: 0,
            id: 'shirtf1'
          }
        ],
        Camisetaf2: [
          {
            label: 'Atasan Crop / Top',
            default: 0,
            max: 12,
            min: 0,
            id: 'shirtf2'
          }
        ],
        Camisetaf3: [
          {
            label: 'Blus',
            default: 0,
            max: 20,
            min: 0,
            id: 'shirtf3'
          }
        ],
        Camisetaf4: [
          {
            label: 'Korset',
            default: 0,
            max: 16,
            min: 0,
            id: 'shirtf4'
          }
        ],
        Camisetaf5: [
          {
            label: 'Kaos',
            default: 0,
            max: 35,
            min: 0,
            id: 'shirtf5'
          }
        ],
        Camisetaf6: [
          {
            label: 'Hoodie / Sweater',
            default: 0,
            max: 35,
            min: 0,
            id: 'shirtf6'
          }
        ],  

        Calcaf1: [
          {
            label: 'Bikini',
            default: 0,
            max: 12,
            min: 0,
            id: 'pantsf1'
          }
        ],
        Calcaf2: [
          {
            label: 'Celana Kasual',
            default: 0,
            max: 16,
            min: 0,
            id: 'pantsf2'
          }
        ],
        Calcaf3: [
          {
            label: 'Celana Olahraga',
            default: 0,
            max: 31,
            min: 0,
            id: 'pantsf3'
          }
        ],
        Calcaf4: [
          {
            label: 'Celana Cargo',
            default: 0,
            max: 40,
            min: 0,
            id: 'pantsf4'
          }
        ],
        Calcaf5: [
          {
            label: 'Celana Kasual 2',
            default: 0,
            max: 6,
            min: 0,
            id: 'pantsf5'
          }
        ],
        Calcaf6: [
          {
            label: 'Celana Pendek',
            default: 0,
            max: 11,
            min: 0,
            id: 'pantsf6'
          }
        ],


        Sapatof1: [
          {
            label: 'Sandal',
            default: 0,
            max: 24,
            min: 0,
            id: 'shoesf1'
          }
        ],
        Sapatof2: [
          {
            label: 'Selop',
            default: 0,
            max: 15,
            min: 0,
            id: 'shoesf2'
          }
        ],
        Sapatof3: [
          {
            label: 'Selop & Kaus Kaki',
            default: 0,
            max: 21,
            min: 0,
            id: 'shoesf3'
          }
        ],
        Sapatof4: [
          {
            label: 'Sneakers 1',
            default: 0,
            max: 16,
            min: 0,
            id: 'shoesf4'
          }
        ],
        Sapatof5: [
          {
            label: 'Sepatu Kanvas',
            default: 0,
            max: 55,
            min: 0,
            id: 'shoesf5'
          }
        ],
        Sapatof6: [
          {
            label: 'Sneakers 2',
            default: 0,
            max: 23,
            min: 0,
            id: 'shoesf6'
          }
        ],
        Sapatof7: [
          {
            label: 'Sepatu Hak Tinggi',
            default: 0,
            max: 16,
            min: 0,
            id: 'shoesf7'
          }
        ],


        Acessoriosf1: [
          {
            label: 'Tas Ransel',
            default: 0,
            max: 28,
            min: 0,
            id: 'Mochilaf'
          }
        ],

        Acessoriosf2: [
          {
            label: 'Jam Tangan 1',
            default: 0,
            max: 4,
            min: 0,
            id: 'relogiof1'
          }
        ],

        Acessoriosf3: [
          {
            label: 'Jam Tangan 2',
            default: 0,
            max: 6,
            min: 0,
            id: 'relogiof2'
          }
        ],

        Acessoriosf4: [
          {
            label: 'Anting 1',
            default: 0,
            max: 3,
            min: 0,
            id: 'brincof1'
          }
        ],
        Acessoriosf5: [
          {
            label: 'Anting 2',
            default: 0,
            max: 4,
            min: 0,
            id: 'brincof2'
          }
        ],
        Acessoriosf6: [
          {
            label: 'Anting 3',
            default: 0,
            max: 3,
            min: 0,
            id: 'brincof3'
          }
        ],
        Acessoriosf7: [
          {
            label: 'Anting 4',
            default: 0,
            max: 3,
            min: 0,
            id: 'brincof4'
          }
        ],
        Acessoriosf8: [
          {
            label: 'Masker 1',
            default: 0,
            max: 17,
            min: 0,
            id: 'mascaraf1'
          }
        ],
        Acessoriosf9: [
          {
            label: 'Masker 2',
            default: 0,
            max: 20,
            min: 0,
            id: 'mascaraf2'
          }
        ],



        // MASCULINO
        Camiseta1: [
          {
            label: 'Singlet / Tanktop',
            default: 0,
            max: 26,
            min: 0,
            id: 'shirt1'
          }
        ],
        Camiseta2: [
          {
            label: 'Kaos & Kemeja',
            default: 0,
            max: 87,
            min: 0,
            id: 'shirt2'
          }
        ],
        Camiseta3: [
          {
            label: 'Hoodie / Sweater',
            default: 0,
            max: 35,
            min: 0,
            id: 'shirt3'
          }
        ],
        Camiseta4: [
          {
            label: 'Jaket',
            default: 0,
            max: 32,
            min: 0,
            id: 'shirt4'
          }
        ],
        Calca1: [
          {
            label: 'Celana Jeans',
            default: 0,
            max: 17,
            min: 0,
            id: 'pants1'
          }
        ],
        Calca2: [
          {
            label: 'Celana Olahraga',
            default: 0,
            max: 31,
            min: 0,
            id: 'pants2'
          }
        ],
        Calca3: [
          {
            label: 'Celana Cargo Pendek',
            default: 0,
            max: 11,
            min: 0,
            id: 'pants3'
          }
        ],
        Calca4: [
          {
            label: 'Celana Cargo',
            default: 0,
            max: 40,
            min: 0,
            id: 'pants4'
          }
        ],
        Calca5: [
          {
            label: 'Celana Pendek 1',
            default: 0,
            max: 34,
            min: 0,
            id: 'pants5'
          }
        ],
        Calca6: [
          {
            label: 'Celana Pendek 2',
            default: 0,
            max: 16,
            min: 0,
            id: 'pants6'
          }
        ],
        Calca7: [
          {
            label: 'Celana Pendek 3',
            default: 0,
            max: 40,
            min: 0,
            id: 'pants7'
          }
        ],



        Sapato1: [
          {
            label: 'Sandal',
            default: 0,
            max: 24,
            min: 0,
            id: 'shoes1'
          }
        ],
        Sapato2: [
          {
            label: 'Selop',
            default: 0,
            max: 15,
            min: 0,
            id: 'shoes2'
          }
        ],
        Sapato3: [
          {
            label: 'Selop & Kaus Kaki',
            default: 0,
            max: 21,
            min: 0,
            id: 'shoes3'
          }
        ],
        Sapato4: [
          {
            label: 'Sneakers 1',
            default: 0,
            max: 16,
            min: 0,
            id: 'shoes4'
          }
        ],
        Sapato5: [
          {
            label: 'Sepatu Kanvas',
            default: 0,
            max: 55,
            min: 0,
            id: 'shoes5'
          }
        ],
        Sapato6: [
          {
            label: 'Sneakers 2',
            default: 0,
            max: 23,
            min: 0,
            id: 'shoes6'
          }
        ],
        Sapato7: [
          {
            label: 'Sepatu Bot',
            default: 0,
            max: 31,
            min: 0,
            id: 'shoes7'
          }
        ],


        Acessorios1: [
          {
            label: 'Anting 1',
            default: 0,
            max: 5,
            min: 0,
            id: 'Brinco1'
          }
        ],
        Acessorios2: [
          {
            label: 'Anting 2',
            default: 0,
            max: 3,
            min: 0,
            id: 'Brinco2'
          }
        ],
        Acessorios3: [
          {
            label: 'Anting 3',
            default: 0,
            max: 3,
            min: 0,
            id: 'Brinco3'
          }
        ],
        Acessorios4: [
          {
            label: 'Anting 4',
            default: 0,
            max: 4,
            min: 0,
            id: 'Brinco4'
          }
        ],
        Acessorios5: [
          {
            label: 'Topi',
            default: 0,
            max: 18,
            min: 0,
            id: 'hat'
          }
        ],
        Acessorios6: [
          {
            label: 'Kalung',
            default: 0,
            max: 20,
            min: 0,
            id: 'corrente'
          }
        ],
        Acessorios7: [
          {
            label: 'Rompi',
            default: 0,
            max: 1,
            min: 0,
            id: 'colete'
          }
        ],
        Acessorios8: [
          {
            label: 'Kacamata 1',
            default: 0,
            max: 8,
            min: 0,
            id: 'oculos1'
          }
        ],
        Acessorios9: [
          {
            label: 'Kacamata 2',
            default: 0,
            max: 9,
            min: 0,
            id: 'oculos2'
          }
        ],

        Acessorios10: [
          {
            label: 'Tas Ransel',
            default: 0,
            max: 28,
            min: 0,
            id: 'Mochila'
          }
        ],

        Acessorios11: [
          {
            label: 'Jam Tangan 1',
            default: 0,
            max: 4,
            min: 0,
            id: 'relogio1'
          }
        ],

        Acessorios12: [
          {
            label: 'Jam Tangan 2',
            default: 0,
            max: 6,
            min: 0,
            id: 'relogio2'
          }
        ],

        Acessorios13: [
          {
            label: 'Masker 1',
            default: 0,
            max: 17,
            min: 0,
            id: 'mascara1'
          }
        ],
        Acessorios14: [
          {
            label: 'Masker 2',
            default: 0,
            max: 20,
            min: 0,
            id: 'mascara2'
          }
        ],       
    },
});