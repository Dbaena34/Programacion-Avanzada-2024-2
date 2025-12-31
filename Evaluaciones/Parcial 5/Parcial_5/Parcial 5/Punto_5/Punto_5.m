% Cargar datos desde el archivo de Excel usando readtable
filename = 'Punto_5.xlsx';
try
    data = readtable(filename, 'Sheet', 1);  % Usar el índice para la primera hoja

  % Intentar leer datos de la hoja 1
    disp('Datos leídos correctamente:');
    disp(data);
catch ME
    disp('Error al leer el archivo:');
    disp(ME.message);
end

% Convertir las columnas de la tabla a vectores para X e Y
X = data{:, 1};  % Primera columna como coordenadas X
Y = data{:, 2};  % Segunda columna como coordenadas Y

% Punto a: Calcular la distancia de cada punto al origen (0,0)
distancias = sqrt(X.^2 + Y.^2);

% Identificar la distancia máxima y mínima y sus índices
[max_distancia, idx_max] = max(distancias);
[min_distancia, idx_min] = min(distancias);

% Graficar los puntos en azul
figure;
plot(X, Y, 'bo'); % 'bo' para puntos azules
hold on;

% Cambiar a color rojo los puntos con la mayor y menor distancia
plot(X(idx_max), Y(idx_max), 'ro', 'MarkerSize', 8); % Punto de mayor distancia en rojo
plot(X(idx_min), Y(idx_min), 'ro', 'MarkerSize', 8); % Punto de menor distancia en rojo

title('Distancias de los puntos al origen (0,0)');
xlabel('X');
ylabel('Y');
legend('Puntos', 'Mayor y Menor distancia');
hold off;

% Mostrar en pantalla la mayor y menor distancia y sus puntos
disp(['Mayor distancia: ', num2str(max_distancia), ' en el punto (', num2str(X(idx_max)), ',', num2str(Y(idx_max)), ')']);
disp(['Menor distancia: ', num2str(min_distancia), ' en el punto (', num2str(X(idx_min)), ',', num2str(Y(idx_min)), ')']);

% Punto c: Pedir al usuario una nueva coordenada como origen
prompt = {'Ingrese coordenada X del nuevo origen:', 'Ingrese coordenada Y del nuevo origen:'};
title_dlg = 'Nueva Coordenada de Origen';
dims = [1 35];
respuesta = inputdlg(prompt, title_dlg, dims);

% Convertir respuesta a valores numéricos
x_nuevo_origen = str2double(respuesta{1});
y_nuevo_origen = str2double(respuesta{2});

% Calcular distancias con respecto al nuevo origen
distancias_nuevo_origen = sqrt((X - x_nuevo_origen).^2 + (Y - y_nuevo_origen).^2);

% Identificar la distancia máxima y mínima y sus índices para el nuevo origen
[max_distancia_nueva, idx_max_nueva] = max(distancias_nuevo_origen);
[min_distancia_nueva, idx_min_nueva] = min(distancias_nuevo_origen);

% Graficar de nuevo los puntos con el nuevo origen
figure;
plot(X, Y, 'bo'); % 'bo' para puntos azules
hold on;

% Cambiar a color rojo los puntos con la mayor y menor distancia con respecto al nuevo origen
plot(X(idx_max_nueva), Y(idx_max_nueva), 'ro', 'MarkerSize', 8); % Mayor distancia
plot(X(idx_min_nueva), Y(idx_min_nueva), 'ro', 'MarkerSize', 8); % Menor distancia

% Graficar el nuevo origen en verde
plot(x_nuevo_origen, y_nuevo_origen, 'go', 'MarkerSize', 8); % Nuevo origen en verde

title(['Distancias de los puntos al nuevo origen (', num2str(x_nuevo_origen), ',', num2str(y_nuevo_origen), ')']);
xlabel('X');
ylabel('Y');
legend('Puntos', 'Mayor y Menor distancia', 'Nuevo origen');
hold off;

% Mostrar en pantalla la mayor y menor distancia y sus puntos con el nuevo origen
disp(['Mayor distancia desde el nuevo origen: ', num2str(max_distancia_nueva), ' en el punto (', num2str(X(idx_max_nueva)), ',', num2str(Y(idx_max_nueva)), ')']);
disp(['Menor distancia desde el nuevo origen: ', num2str(min_distancia_nueva), ' en el punto (', num2str(X(idx_min_nueva)), ',', num2str(Y(idx_min_nueva)), ')']);

% Punto d: Guardar los datos en la segunda hoja de Excel usando writematrix
output_data = [X Y distancias distancias_nuevo_origen];
writematrix(output_data, filename, 'Sheet', 'Hoja2');
