UN(1).nombre='ITM';%Definicion de estructura
UN(1).programa='Ing. Mecatronica';
UN(1).Num_est=26000;

UN(2).nombre='EIA';%Definicion de estructura
UN(2).programa='Ing. Mecatronica';
UN(2).Num_est=30000;


clc
clear

%data=readtable("Datos.xlsx");
data2=readcell("Datos.xlsx");
data3=cell2struct(data2(2:end,:), {'cc','edad','sexo','hijos','ES'},2);()

mensaje=['Promedio de edad', num2str(s/length(data3))];
    disp(mensaje)
    msgbox(mensaje)
