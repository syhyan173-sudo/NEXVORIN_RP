forward CreateShopCefUIs();
forward CreateInventoryUI();
forward CreateWarung1UI();
forward CreateClothesShopUI();
forward CreateElectronicShopUI();
forward CreateCardealerCEFUI();
forward CreateATMCefUI();
forward CreateGarageCefUI();


enum
{
    SHOP_MARKET = 0,
    SHOP_ELECTRONIC,
    SHOP_EMS
};

CreateShopCefUIs()
{
    CreateWarung1UI();
    CreateClothesShopUI();
    CreateInventoryUI();
    CreateElectronicShopUI();
    CreateCardealerCEFUI();
    CreateATMCefUI();
    CreateGarageCefUI();
    return 1;
}
