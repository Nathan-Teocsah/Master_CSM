clear;
clc;

% Points initiaux
x0 = [-1; 1];

%% Fonction (a)
f = @(x) x(1)^2 + 6*x(1)*x(2) + ...
    25*x(2)^2 - 12*x(1) - 2*x(2) - 6;

gradf = @(x) [
    2*x(1)+6*x(2)-12;
    6*x(1)+50*x(2)-2
];

%% SDM
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);

fSD = f(xSD);
fCG = f(xCG);

fprintf('\n--- Fonction (a) ---\n');

fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol);


fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG);


%% Fonction (b)
f = @(x) 100*(x(2)-x(1)^2)^2 + (1-x(1))^2;

gradf = @(x) [
    -400*(x(2)-x(1)^2)*x(1) - 2*(1-x(1));
    200*(x(2)-x(1)^2)
];

%% SDM
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);

fSD = f(xSD);
fCG = f(xCG);

fprintf('\n--- Fonction (b) ---\n');

fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol);


fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG);


%% Fonction (d)
f = @(x) 100*(x(2)-x(1)^2)^2 + (1-x(1))^2;

gradf = @(x) [
    -400*(x(2)-x(1)^2)*x(1) - 2*(1-x(1));
    200*(x(2)-x(1)^2)
];

%% SDM
[xSD, itSD, real_tol] = SDM(x0,f,gradf);
[xCG, itCG, real_tol_CG] = CGM(x0,f,gradf);

fSD = f(xSD);
fCG = f(xCG);

fprintf('\n--- Fonction (b) ---\n');

fprintf('SDM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f\n', ...
    xSD(1),xSD(2),fSD,itSD,real_tol);


fprintf('CGM : x = [%f %f], f(x) = %f, iter = %d, real_tol = %f\n', ...
    xCG(1),xCG(2),fCG,itCG,real_tol_CG);
