function [xmin,iter,real_tol] = CGM(x0,f,gradf,tol=1e-6,nb_iter=10000)
  x_k = x0;
  r_k = gradf(x_k);
  d_k = -r_k;
  iter=0;
  while (iter < nb_iter && norm(r_k) >= tol)
    iter = iter + 1;
    r_m1 = r_k;
    rho_k = arjimo(x_k,d_k,f,gradf);
    x_k = x_k + rho_k*d_k;
    r_k = gradf(x_k);
    beta = (r_k/r_m1)^2;
    d_k = -r_k + beta*d_k;
  end
  xmin = x_k;
  real_tol = norm(r_k);
end
