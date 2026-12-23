{ lib
, stdenv
, cjson
, libevdev
, pkg-config
}:
stdenv.mkDerivation (finalAttrs: {
  pname = "nimpad";
  version = "xxx";

  src = ./.;

  strictDeps = true;

  nativeBuildInputs = [
    pkg-config
  ];

  buildInputs = [
    cjson
    libevdev
  ];

  installPhase = ''
    runHook preInstall

    mkdir -p $out/bin
    install -m755 main $out/bin/nimpad

    runHook postInstall
  '';

  meta = with lib; {
    description = "A Nim based client for a DIY macropad";
    homepage = "https://github.com/PassiveLemon/nimpad";
    changelog = "https://github.com/PassiveLemon/nimpad/releases/tag/${finalAttrs.version}";
    license = licenses.gpl3;
    maintainers = with maintainers; [ passivelemon ];
    platforms = [ "x86_64-linux" ];
    mainProgram = "nimpad";
  };
})

