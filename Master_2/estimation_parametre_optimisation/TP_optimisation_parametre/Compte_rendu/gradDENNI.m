function g = gradDENNI(x)

    n = length(x);

    g = zeros(n,1);

    for k = 1:n
        g(k) = 2*k*x(k) + 2*sum(x);
    end

end

