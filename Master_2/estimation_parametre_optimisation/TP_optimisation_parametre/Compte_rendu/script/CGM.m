function [xmin,iter,real_tol] = CGM(x0,f,gradf,explicit="none",tol=1e-6,nb_iter=10000)
  x_k = x0;
  r_k = gradf(x_k);
  d_k = -r_k;
  iter=0;
  while (iter < nb_iter && norm(r_k) >= tol)
    iter = iter + 1;
    r_m1 = r_k;

    if strcmp(explicit,"none")
      rho_k = arjimo(x_k,d_k,f,gradf);
    elseif strcmp(explicit,"quadratique")
      rho_k = quadratique_alpha(x_k,d_k);
    elseif strcmp(explicit,"rosenbrock")
      rho_k = rosenbrock_alpha(x_k,d_k,f);
    else
      rho_k = denni_alpha(x_k,d_k);
    end

    x_k = x_k + rho_k*d_k;
    r_k = gradf(x_k);
    beta = (norm(r_k)/norm(r_m1))^2;
    d_k = -r_k + beta*d_k;
  end
  xmin = x_k;
  real_tol = norm(r_k);
end
