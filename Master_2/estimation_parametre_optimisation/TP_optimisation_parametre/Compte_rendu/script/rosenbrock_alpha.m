function alpha=rosenbrock_alpha(x,d,f)
  d_1=d(1);
  d_2=d(2);
  x_1=x(1);
  x_2=x(2);
  %Calcul des coefficients du polynômes qui annule les valeurs possibles de rho_k
  A = x_2-x_1^2;
  B = d_2-2*d_1*x_1;
  C = -d_1^2;
  a0 = 200*d_2*A-d_1*(400*x_1*A+2-2*x_1);
  b0 = d_1*(-400*x_1*B-400*d_1*A+2*d_1)+200*d_2*B;
  c0 = -400*d_1*(x_1*C+B*d_1)+200*d_2*C;
  d0 = -400*C*d_1^2;
  coeff = [d0 c0 b0 a0];

  % Suppression des coefficients dominants nuls (relativemen aux valeurs des coefficiens
  while length(coeff) > 1 && abs(coeff(1)) < 1e-10
      coeff(1) = [];
  end

  r = roots(coeff);

  % Conservation des racines reelles positives
  candidates=[];
  for i=1:length(r)
    if abs(imag(r(i))) < 1e-10 && real(r(i)) >= 0
      candidates = [candidates real(r(i))];
    end
  end

  if length(candidates)==0
      error('Aucune racine positive trouvee pour rho_k.');
  end

  % Choix du minimum
  alpha = 0;
  v_min = f(x);

  for i = 1:length(candidates)
      z = x + candidates(i)*d;
      value = f(z);

      if value < v_min
          v_min = value;
          alpha = candidates(i);
      end
  end

end
