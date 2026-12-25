
const app = new Vue({
    el: '#police',
    data: {        
    //////////////////////////////////////////////////////////////////                
    //MASCULINO
    //////////////////////////////////////////////////////////////////
        //CAMISA
        Camisa1M: [
            {
              label: 'Seragam Atasan 1',
              default: 0,
              max: 2,
              min: 0,
              id: 'Camisa1M'
            }
        ],
        Camisa2M: [
            {
              label: 'Seragam Atasan 2',
              default: 0,
              max: 1,
              min: 0,
              id: 'Camisa2M'
            }
        ],
        Camisa3M: [
            {
              label: 'Seragam Atasan 3',
              default: 0,
              max: 9,
              min: 0,
              id: 'Camisa3M'
            }
        ],
        Camisa4M: [
            {
              label: 'Seragam Atasan 4',
              default: 0,
              max: 11,
              min: 0,
              id: 'Camisa4M'
            }
        ],
        
        //CALÇA
        Calca1M: [
            {
              label: 'Celana Dinas 1',
              default: 0,
              max: 7,
              min: 0,
              id: 'Calca1M'
            }
        ],
        Calca2M: [
            {
              label: 'Celana Dinas 2',
              default: 0,
              max: 2,
              min: 0,
              id: 'Calca2M'
            }
        ],

        //BOTA
        Bota1M: [
            {
              label: 'Sepatu Dinas 1',
              default: 0,
              max: 1,
              min: 0,
              id: 'Bota1M'
            }
        ],
        Bota2M: [
            {
              label: 'Sepatu Dinas 2',
              default: 0,
              max: 1,
              min: 0,
              id: 'Bota2M'
            }
        ],

        //COLETE
        Colete1M: [
            {
              label: 'Rompi Taktis 1',
              default: 0,
              max: 3,
              min: 0,
              id: 'Colete1M'
            }
        ],
        Colete2M: [
            {
              label: 'Rompi Taktis 2',
              default: 0,
              max: 2,
              min: 0,
              id: 'Colete2M'
            }
        ],
        Colete3M: [
            {
              label: 'Rompi Taktis 3',
              default: 0,
              max: 6,
              min: 0,
              id: 'Colete3M'
            }
        ],


        //Chapeu
        Chapeu1M: [
            {
              label: 'Topi Dinas 1',
              default: 0,
              max: 7,
              min: 0,
              id: 'Chapeu1M'
            }
        ],
        Chapeu2M: [
            {
              label: 'Topi Dinas 2',
              default: 0,
              max: 2,
              min: 0,
              id: 'Chapeu2M'
            }
        ],
        Chapeu3M: [
            {
              label: 'Topi Dinas 3',
              default: 0,
              max: 3,
              min: 0,
              id: 'Chapeu3M'
            }
        ],

        // CINTO
        Cinto1M: [
            {
              label: 'Sabuk Taktis 1',
              default: 0,
              max: 1,
              min: 0,
              id: 'Cinto1M'
            }
        ],



    //////////////////////////////////////////////////////////////////                
    //FEMININO
    //////////////////////////////////////////////////////////////////
        //CAMISA
        Camisa1F: [
            {
              label: 'Seragam Atasan 1',
              default: 0,
              max: 2,
              min: 0,
              id: 'Camisa1F'
            }
        ],
        Camisa2F: [
            {
              label: 'Seragam Atasan 2',
              default: 0,
              max: 1,
              min: 0,
              id: 'Camisa2F'
            }
        ],
        Camisa3F: [
            {
              label: 'Seragam Atasan 3',
              default: 0,
              max: 9,
              min: 0,
              id: 'Camisa3F'
            }
        ],
        Camisa4F: [
            {
              label: 'Seragam Atasan 4',
              default: 0,
              max: 11,
              min: 0,
              id: 'Camisa4F'
            }
        ],

        //CALÇA
        Calca1F: [
            {
              label: 'Celana Dinas 1',
              default: 0,
              max: 7,
              min: 0,
              id: 'Calca1F'
            }
        ],
        Calca2F: [
            {
              label: 'Celana Dinas 2',
              default: 0,
              max: 2,
              min: 0,
              id: 'Calca2F'
            }
        ],

        //BOTA
        Bota1F: [
            {
              label: 'Sepatu Dinas 1',
              default: 0,
              max: 1,
              min: 0,
              id: 'Bota1F'
            }
        ],
        Bota2F: [
            {
              label: 'Sepatu Dinas 2',
              default: 0,
              max: 1,
              min: 0,
              id: 'Bota2F'
            }
        ],

        //COLETE
        Colete1F: [
            {
              label: 'Rompi Taktis 1',
              default: 0,
              max: 3,
              min: 0,
              id: 'Colete1F'
            }
        ],
        Colete2F: [
            {
              label: 'Rompi Taktis 2',
              default: 0,
              max: 2,
              min: 0,
              id: 'Colete2F'
            }
        ],
        Colete3F: [
            {
              label: 'Rompi Taktis 3',
              default: 0,
              max: 6,
              min: 0,
              id: 'Colete3F'
            }
        ],

        //Chapeu
        Chapeu1F: [
            {
              label: 'Topi Dinas 1',
              default: 0,
              max: 2,
              min: 0,
              id: 'Chapeu1F'
            }
        ],
        Chapeu2F: [
            {
              label: 'Topi Dinas 2',
              default: 0,
              max: 3,
              min: 0,
              id: 'Chapeu2F'
            }
        ],
        
        // CINTO
        Cinto1F: [
            {
              label: 'Sabuk Taktis 1',
              default: 0,
              max: 1,
              min: 0,
              id: 'Cinto1F'
            }
        ],
    }
})