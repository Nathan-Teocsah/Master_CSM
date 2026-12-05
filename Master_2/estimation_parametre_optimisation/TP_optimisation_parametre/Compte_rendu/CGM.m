function [xmin,iter,real_tol] = CGM(x0,f,gradf,tol=1e-4,nb_iter=1000)
  x_k = x0;
  r_k = gradf(x_k);
  d_k = -r_k;
  iter=0;
  while (iter < nb_iter && norm(r_k) >= tol)
    iter = iter + 1;
    r_m1 = r_k;

    % Methode d'Armijo
    tau = 0.5;
    c = 1e-4;
    rho_k = 1;
    while f(x_k+rho_k*d_k) > f(x_k)-c*rho_k*norm(d_k)^2
        rho_k = rho_k*tau;
    end

    x_k = x_k + rho_k*d_k;
    r_k = gradf(x_k);

    beta = (r_k/r_m1)^2;

   d_k = -r_k + beta*d_k;
  end
  xmin = x_k;
  real_tol = norm(r_k);
end
