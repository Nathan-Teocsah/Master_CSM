function [xmin,iter,real_tol] = SDM(x0,f,gradf,tol=1e-4,nb_iter=1000)
    % Initialisation
    x_k = x0;
    d_k = -gradf(x_k);
    iter = 0;

    while norm(d_k) >= tol && iter < nb_iter
        iter = iter+1;

        % Methode d'Armijo
        tau = 0.5;
        c = 1e-4;
        rho_k = 1;
        while f(x_k+rho_k*d_k) > f(x_k)-c*rho_k*norm(d_k)^2
            rho_k = rho_k*tau;
        end

        x_k = x_k+rho_k*d_k;
        d_k = -gradf(x_k);
    end

    real_tol = norm(d_k);
    xmin = x_k;
end

