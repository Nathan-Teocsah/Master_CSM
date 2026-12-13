function [xmin,iter,real_tol] = SDM(x0,f,gradf,tol=1e-6,nb_iter=10000)
    % Initialisation
    x_k = x0;
    d_k = -gradf(x_k);
    iter = 0;

    while norm(d_k) >= tol && iter < nb_iter
        iter = iter+1;
        rho_k = arjimo(x_k,d_k,f,gradf);
        x_k = x_k+rho_k*d_k;
        d_k = -gradf(x_k);
    end

    real_tol = norm(d_k);
    xmin = x_k;
end

