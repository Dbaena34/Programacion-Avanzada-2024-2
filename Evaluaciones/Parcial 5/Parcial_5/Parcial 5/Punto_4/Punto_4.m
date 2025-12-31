% Datos de las lecturas de los sensores
lecturas = [
    16, 38, 49,  4, 31;
    12, 48, 32, 26, 34;
    30, 39, 49, 10, 20;
    13,  7, 19, 18,  6;
    27, 48, 46, 12,  6
];

% Punto a: Calcular el promedio de las lecturas por cada muestra
promedios = mean(lecturas, 2);

% Mostrar los promedios
disp('Promedios por cada muestra:');
disp(promedios);

% Punto b: Determinar la muestra con el mayor y el menor promedio
[max_promedio, indice_max] = max(promedios);
[min_promedio, indice_min] = min(promedios);

disp(['La muestra con el mayor promedio es Muestra ', num2str(indice_max), ' con un promedio de ', num2str(max_promedio)]);
disp(['La muestra con el menor promedio es Muestra ', num2str(indice_min), ' con un promedio de ', num2str(min_promedio)]);

% Punto c: Realizar un diagrama de barras para visualizar los promedios
figure;
bar(promedios);
title('Promedio de Lecturas por Muestra');
xlabel('Muestra');
ylabel('Promedio de Lecturas');
xticks(1:5);
xticklabels({'Muestra 1', 'Muestra 2', 'Muestra 3', 'Muestra 4', 'Muestra 5'});

% Punto d: Contar las lecturas menores a 20 por cada muestra
menores_20 = sum(lecturas < 20, 2);

% Mostrar los conteos de lecturas menores a 20
disp('Conteo de lecturas menores a 20 por cada muestra:');
disp(menores_20);

% Punto e: Para las lecturas menores que 20, poner esos datos en cero
lecturas(lecturas < 20) = 0;

% Mostrar la matriz de lecturas modificada
disp('Matriz de lecturas con valores menores a 20 en cero:');
disp(lecturas);
