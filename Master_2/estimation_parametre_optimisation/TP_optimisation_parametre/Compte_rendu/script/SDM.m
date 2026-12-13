function [xmin,iter,real_tol] = SDM(x0,f,gradf,explicit="none",tol=1e-6,nb_iter=10000)
    % Initialisation
    x_k = x0;
    d_k = -gradf(x_k);
    iter = 0;

    while norm(d_k) >= tol && iter < nb_iter
        iter = iter+1;
        if strcmp(explicit,"none")
          rho_k = arjimo(x_k,d_k,f,gradf);
        elseif strcmp(explicit,"quadratique")
          rho_k = quadratique_alpha(x_k,d_k);
        elseif strcmp(explicit,"rosenbrock")
          rho_k = rosenbrock_alpha(x_k,d_k,f);
        else
          rho_k = denni_alpha(x_k,d_k);
        end

        x_k = x_k+rho_k*d_k;
        d_k = -gradf(x_k);
    end

    real_tol = norm(d_k);
    xmin = x_k;
end

