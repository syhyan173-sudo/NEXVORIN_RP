(function (global) {
    'use strict';

    var BASE_WIDTH = 1280;
    var BASE_HEIGHT = 720;
    var MIN_SCALE = 0.36;
    var MAX_SCALE = 2.25;

    function updateScale() {
        var vw = global.innerWidth || document.documentElement.clientWidth || BASE_WIDTH;
        var vh = global.innerHeight || document.documentElement.clientHeight || BASE_HEIGHT;
        var ratio = Math.min(vw / BASE_WIDTH, vh / BASE_HEIGHT);
        var scale = Math.max(MIN_SCALE, Math.min(MAX_SCALE, ratio));
        document.documentElement.style.setProperty('--ui-scale', scale.toFixed(4));
    }

    updateScale();
    global.addEventListener('resize', updateScale);
    global.addEventListener('orientationchange', function () {
        global.setTimeout(updateScale, 60);
    });
    if (document.readyState === 'loading') {
        document.addEventListener('DOMContentLoaded', updateScale);
    }
})(window);
